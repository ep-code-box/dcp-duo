#!/bin/bash
# Preview merging upstream/main into HEAD including local edits and non-ignored new files.
# Exit 0 = clean textual merge, 1 = conflicts, 2 = check failed. Requires Git >= 2.38.
set -eu
trap 'exit 2' ERR
cd "$(git rev-parse --show-toplevel)"
remote=upstream
if ! git remote get-url upstream >/dev/null 2>&1; then remote=origin; fi
case "${1:-}" in
    --offline) ;;
    '') git fetch --no-tags "$remote" "refs/heads/main:refs/remotes/$remote/main" ;;
    *) echo "Usage: $0 [--offline]" >&2; exit 2 ;;
esac
tip=$(git rev-parse --verify "refs/remotes/$remote/main^{commit}")
base=$(git merge-base HEAD "$tip")
echo "HEAD $(git rev-parse --short HEAD), $remote/main $(git rev-parse --short "$tip"), incoming commits $(git rev-list --count "$base..$tip")"
# Keep even the uncommitted blobs and synthetic commit out of the repository.
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
objects=$(git rev-parse --path-format=absolute --git-path objects)
mkdir "$tmp/objects"
export GIT_INDEX_FILE="$tmp/index" GIT_OBJECT_DIRECTORY="$tmp/objects"
export GIT_ALTERNATE_OBJECT_DIRECTORIES="$objects${GIT_ALTERNATE_OBJECT_DIRECTORIES:+:$GIT_ALTERNATE_OBJECT_DIRECTORIES}"
git read-tree HEAD
git -c core.fsmonitor=false add -A -- .
snapshot=$(git -c user.name=Preview -c user.email=preview@localhost commit-tree "$(git write-tree)" -p HEAD -m preview)
status=0
git merge-tree --write-tree --name-only --no-messages "$snapshot" "$tip" > "$tmp/result" || status=$?
if ((status > 1)); then exit 2; fi
tail -n +2 "$tmp/result" > "$tmp/conflicts"
echo "Conflicting paths: $(awk 'END {print NR}' "$tmp/conflicts")"
cat "$tmp/conflicts"
echo 'This checks text conflicts only. Build and runtime verification are still required.'
exit "$status"
