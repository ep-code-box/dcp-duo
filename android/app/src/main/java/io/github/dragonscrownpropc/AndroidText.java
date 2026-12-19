// SPDX-License-Identifier: GPL-2.0-or-later
package io.github.dragonscrownpropc;

import java.io.File;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.Collections;
import java.util.HashMap;
import java.util.Map;

/**
 * The Android screens' own text in the launcher's language (English or Portuguese (Brazil)), keyed by the English text,
 * as launcher/localization does for the launcher. Read from the game's dcp.ini each time a screen is built, so a change
 * on the launcher applies at once; the system language and the game's language are never used.
 */
final class AndroidText {
    static final String ENGLISH_KEY = "english";
    static final String PORTUGUESE_BRAZIL_KEY = "brazilian_portuguese";
    static final AndroidText ENGLISH = new AndroidText(false);
    static final AndroidText PORTUGUESE_BRAZIL = new AndroidText(true);
    static final AndroidText KOREAN = new AndroidText(false, true);

    private static final Map<String, String> PT_BR;
    private static final Map<String, String> KO;
    static final String KOREAN_KEY = "korean";

    static {
        Map<String, String> m = new HashMap<>();
        // Game menu
        m.put("Game menu", "Menu do jogo");
        m.put("Options (graphics, gameplay, trophies, cheats)", "Opções (gráficos, jogabilidade, troféus, trapaças)");
        m.put("Comms Wheel (online: right stick picks, Cross sends, Circle cancels)",
                "Roda de comunicação (online: o analógico direito escolhe, Xis envia, Bola cancela)");
        m.put("Touchpad right click", "Clique direito do touchpad");
        m.put("On-screen Controller", "Controle na tela");
        m.put("Show virtual controls during gameplay, even when a physical controller is connected",
                "Mostra os controles virtuais durante o jogo, mesmo com um controle físico conectado");
        m.put("Show Settings Button", "Mostrar botão de configurações");
        m.put("The ≡ button at the top of the screen. When Off, open this menu with the Android Back gesture or button; the launcher's Controls page turns it back on",
                "O botão ≡ no alto da tela. Desligado, abra este menu com o gesto ou o botão Voltar do Android; a página Controles do launcher o liga de novo");
        m.put("On", "Ligado");
        m.put("Off", "Desligado");
        m.put("Opacity", "Opacidade");
        m.put("Size", "Tamanho");
        m.put("Cursor sensitivity (right stick)", "Sensibilidade do cursor (analógico direito)");
        m.put("Direct Touch (the game's pointer follows your finger)", "Toque direto (o ponteiro do jogo segue o seu dedo)");
        m.put("Pointer above the finger", "Ponteiro acima do dedo");
        m.put("Floating left stick (appears under the thumb on the left half)",
                "Analógico esquerdo flutuante (aparece sob o polegar na metade esquerda)");
        m.put("Edit controller layout", "Editar layout do controle");
        m.put("Reset controller layout", "Redefinir layout do controle");
        m.put("Reset controller layout?", "Redefinir o layout do controle?");
        m.put("All buttons go back to their default places, sizes and opacity.",
                "Todos os botões voltam às posições, aos tamanhos e à opacidade padrão.");
        m.put("All buttons go back to their default places and sizes.",
                "Todos os botões voltam às posições e aos tamanhos padrão.");
        m.put("Cancel", "Cancelar");
        m.put("Reset", "Redefinir");
        m.put("Resume", "Continuar");
        m.put("Exit Game", "Sair do jogo");
        m.put("Exit the game?", "Sair do jogo?");
        m.put("The game closes after any save in progress, as the title menu's Exit Game.",
                "O jogo fecha depois de concluir o salvamento em andamento, como o Sair do jogo do menu principal.");
        m.put("Exit", "Sair");
        // Layout editor and game screen
        m.put("RESET", "PADRÃO");
        m.put("DONE", "CONCLUIR");
        m.put("Drag a button to move and select it", "Arraste um botão para movê-lo e selecioná-lo");
        m.put("Drag to move · −/+ to resize · DONE when finished",
                "Arraste para mover · −/+ para redimensionar · CONCLUIR ao terminar");
        m.put("On-screen PlayStation controller", "Controle PlayStation na tela");
        m.put("On-screen Xbox controller", "Controle Xbox na tela");
        m.put("Enter text", "Digite o texto");
        m.put("OK", "OK");
        m.put("Back returns to the launcher.", "Voltar retorna ao launcher.");
        // Launcher screen
        m.put("Hide keyboard", "Ocultar teclado");
        m.put("Link not opened", "Link não aberto");
        m.put("No browser or app on this device can open this link.",
                "Nenhum navegador ou app neste dispositivo consegue abrir este link.");
        m.put("This address cannot be opened on Android.", "Este endereço não pode ser aberto no Android.");
        m.put("Copy link", "Copiar link");
        m.put("Link copied", "Link copiado");
        m.put("Close", "Fechar");
        m.put("The launcher could not start; the session log has the reason.",
                "O launcher não conseguiu iniciar; o registro da sessão tem o motivo.");
        m.put("Open recovery tools", "Abrir ferramentas de recuperação");
        // Recovery tools
        m.put("Recovery tools", "Ferramentas de recuperação");
        m.put("Check and diagnose the game outside the launcher. Each action runs in a separate process.",
                "Verifique e diagnostique o jogo fora do launcher. Cada ação é executada em um processo separado.");
        m.put("Installed game information", "Informações do jogo instalado");
        m.put("Check installed game", "Verificar jogo instalado");
        m.put("Device diagnostics", "Diagnóstico do dispositivo");
        m.put("Vulkan capability report", "Relatório de recursos do Vulkan");
        m.put("Export diagnostic log", "Exportar registro de diagnóstico");
        m.put("Log copy for USB (Download)", "Cópia dos registros para USB (Download)");
        m.put("While on, a filtered copy of the session logs is kept in Download/DragonsCrownProPC/Logs "
                + "for collecting over USB; return to the launcher to fill it. Other apps that open Downloads can read it.",
                "Enquanto ligada, uma cópia filtrada dos registros das sessões fica em Download/DragonsCrownProPC/Logs "
                + "para ser coletada por USB; volte ao launcher para preenchê-la. Outros apps que abrem Downloads podem lê-la.");
        m.put("Back to the launcher", "Voltar ao launcher");
        m.put("Cancel the running operation", "Cancelar a operação em andamento");
        m.put("Stop the operation now", "Parar a operação agora");
        m.put("Idle", "Ocioso");
        m.put("Wait for the running operation to finish.", "Aguarde a operação em andamento terminar.");
        m.put("Running…", "Executando…");
        m.put("Already installed", "Já instalado");
        m.put("Reinstall", "Reinstalar");
        m.put("Keep the installation", "Manter a instalação");
        m.put("%s is already installed and ready.\n\nReinstall extracts and prepares the whole package again, which takes "
                + "several minutes. The current installation stays in place until the new one is complete and verified; a "
                + "failed or cancelled reinstall leaves it unchanged.",
                "%s já está instalado e pronto.\n\nReinstalar extrai e prepara o pacote inteiro de novo, o que leva vários "
                + "minutos. A instalação atual continua no lugar até a nova estar completa e verificada; uma reinstalação "
                + "com falha ou cancelada a deixa inalterada.");
        m.put("This build", "Esta versão");
        // Installation progress
        m.put("Reading game metadata", "Lendo os metadados do jogo");
        m.put("Validating source", "Validando a origem");
        m.put("Extracting or importing files", "Extraindo ou importando arquivos");
        m.put("Preparing executable", "Preparando o executável");
        m.put("Generating runtime data", "Gerando dados de execução");
        m.put("Validating installation", "Validando a instalação");
        m.put("Activating installation", "Ativando a instalação");
        m.put("Starting…", "Iniciando…");
        m.put("Stage %d of %d: %s", "Etapa %d de %d: %s");
        m.put("Game: ", "Jogo: ");
        m.put("File: ", "Arquivo: ");
        m.put("Processed: %s of %s (%d%%)", "Processado: %s de %s (%d%%)");
        m.put("Speed: %.1f MiB/s", "Velocidade: %.1f MiB/s");
        m.put(", about %s left", ", cerca de %s restantes");
        m.put(", ETA: Calculating", ", tempo restante: calculando");
        m.put("Speed: Calculating, ETA: Calculating", "Velocidade: calculando, tempo restante: calculando");
        m.put("Elapsed: %d:%02d", "Decorrido: %d:%02d");
        m.put("Result: ", "Resultado: ");
        m.put("Time: %d:%02d", "Tempo: %d:%02d");
        m.put("Installed", "Instalado");
        m.put("Cancelled; the previous installation is unchanged", "Cancelado; a instalação anterior não foi alterada");
        m.put("Failed; the previous installation is unchanged", "Falhou; a instalação anterior não foi alterada");
        m.put("Failed: %s; the previous installation is unchanged", "Falhou: %s; a instalação anterior não foi alterada");
        PT_BR = Collections.unmodifiableMap(m);
        // dcp Duo: Korean, for the Korean launcher and the Korean game text.
        m = new HashMap<>();
        m.put("Game menu", "게임 메뉴");
        m.put("Options (graphics, gameplay, trophies, cheats)", "옵션 (그래픽, 게임플레이, 트로피, 치트)");
        m.put("Comms Wheel (online: right stick picks, Cross sends, Circle cancels)", "통신 휠 (온라인: 오른쪽 스틱으로 고르고 ×로 보내기, ○로 취소)");
        m.put("Touchpad right click", "터치패드 오른쪽 클릭");
        m.put("On-screen Controller", "화면 가상 패드");
        m.put("Show virtual controls during gameplay, even when a physical controller is connected", "게임 중 화면에 가상 버튼을 보여 줍니다. 실제 컨트롤러가 연결돼 있어도 보입니다");
        m.put("Show Settings Button", "설정 버튼 보이기");
        m.put("The ≡ button at the top of the screen. When Off, open this menu with the Android Back gesture or button; the launcher's Controls page turns it back on", "화면 위쪽의 ≡ 버튼입니다. 끄면 안드로이드 뒤로 가기로 이 메뉴를 엽니다. 런처의 조작 페이지에서 다시 켤 수 있습니다");
        m.put("On", "켜짐");
        m.put("Off", "꺼짐");
        m.put("Opacity", "투명도");
        m.put("Size", "크기");
        m.put("Cursor sensitivity (right stick)", "커서 감도 (오른쪽 스틱)");
        m.put("Direct Touch (the game's pointer follows your finger)", "직접 터치 (게임 커서가 손가락을 따라감)");
        m.put("Pointer above the finger", "커서를 손가락 위에");
        m.put("Floating left stick (appears under the thumb on the left half)", "떠다니는 왼쪽 스틱 (왼쪽 절반에서 엄지 밑에 나타남)");
        m.put("Edit controller layout", "버튼 배치 편집");
        m.put("Reset controller layout", "버튼 배치 초기화");
        m.put("Reset controller layout?", "버튼 배치를 초기화할까요?");
        m.put("All buttons go back to their default places, sizes and opacity.", "모든 버튼이 기본 위치·크기·투명도로 돌아갑니다.");
        m.put("All buttons go back to their default places and sizes.", "모든 버튼이 기본 위치·크기로 돌아갑니다.");
        m.put("Cancel", "취소");
        m.put("Reset", "초기화");
        m.put("Resume", "계속하기");
        m.put("Exit Game", "게임 종료");
        m.put("Exit the game?", "게임을 종료할까요?");
        m.put("The game closes after any save in progress, as the title menu's Exit Game.", "진행 중인 저장을 마친 뒤 게임이 닫힙니다. 타이틀 메뉴의 게임 종료와 같습니다.");
        m.put("Exit", "종료");
        m.put("RESET", "초기화");
        m.put("DONE", "완료");
        m.put("Drag a button to move and select it", "버튼을 끌어서 옮기고 선택하세요");
        m.put("Drag to move · −/+ to resize · DONE when finished", "끌어서 이동 · −/+로 크기 · 끝나면 완료");
        m.put("On-screen PlayStation controller", "화면 플레이스테이션 패드");
        m.put("On-screen Xbox controller", "화면 엑스박스 패드");
        m.put("Enter text", "글자 입력");
        m.put("OK", "확인");
        m.put("Back returns to the launcher.", "뒤로 가기를 누르면 런처로 돌아갑니다.");
        m.put("Hide keyboard", "키보드 숨기기");
        m.put("Link not opened", "링크를 열지 못함");
        m.put("No browser or app on this device can open this link.", "이 기기에 이 링크를 열 수 있는 브라우저나 앱이 없습니다.");
        m.put("This address cannot be opened on Android.", "이 주소는 안드로이드에서 열 수 없습니다.");
        m.put("Copy link", "링크 복사");
        m.put("Link copied", "링크를 복사했습니다");
        m.put("Close", "닫기");
        m.put("The launcher could not start; the session log has the reason.", "런처를 시작하지 못했습니다. 이유는 세션 로그에 있습니다.");
        m.put("Open recovery tools", "복구 도구 열기");
        m.put("Recovery tools", "복구 도구");
        m.put("Check and diagnose the game outside the launcher. Each action runs in a separate process.", "런처 밖에서 게임을 점검하고 진단합니다. 각 작업은 별도 프로세스에서 실행됩니다.");
        m.put("Installed game information", "설치된 게임 정보");
        m.put("Check installed game", "설치된 게임 점검");
        m.put("Device diagnostics", "기기 진단");
        m.put("Vulkan capability report", "Vulkan 기능 보고서");
        m.put("Export diagnostic log", "진단 로그 내보내기");
        m.put("Log copy for USB (Download)", "USB용 로그 사본 (Download)");
        m.put("Back to the launcher", "런처로 돌아가기");
        m.put("Cancel the running operation", "진행 중인 작업 취소");
        m.put("Stop the operation now", "지금 작업 중단");
        m.put("Idle", "대기 중");
        m.put("Wait for the running operation to finish.", "진행 중인 작업이 끝날 때까지 기다려 주세요.");
        m.put("Running…", "실행 중…");
        m.put("Already installed", "이미 설치됨");
        m.put("Reinstall", "다시 설치");
        m.put("Keep the installation", "설치 유지");
        m.put("This build", "이 빌드");
        m.put("Reading game metadata", "게임 정보 읽는 중");
        m.put("Validating source", "원본 확인 중");
        m.put("Extracting or importing files", "파일 풀거나 가져오는 중");
        m.put("Preparing executable", "실행 파일 준비 중");
        m.put("Generating runtime data", "실행 데이터 만드는 중");
        m.put("Validating installation", "설치 확인 중");
        m.put("Activating installation", "설치 적용 중");
        m.put("Starting…", "시작하는 중…");
        m.put("Stage %d of %d: %s", "%d/%d단계: %s");
        m.put("Game: ", "게임: ");
        m.put("File: ", "파일: ");
        m.put("Processed: %s of %s (%d%%)", "처리: %s / %s (%d%%)");
        m.put("Speed: %.1f MiB/s", "속도: %.1f MiB/s");
        m.put(", about %s left", ", 약 %s 남음");
        m.put(", ETA: Calculating", ", 남은 시간: 계산 중");
        m.put("Speed: Calculating, ETA: Calculating", "속도: 계산 중, 남은 시간: 계산 중");
        m.put("Elapsed: %d:%02d", "경과: %d:%02d");
        m.put("Result: ", "결과: ");
        m.put("Time: %d:%02d", "시간: %d:%02d");
        m.put("Installed", "설치됨");
        m.put("Cancelled; the previous installation is unchanged", "취소됨. 이전 설치는 그대로입니다");
        m.put("Failed; the previous installation is unchanged", "실패. 이전 설치는 그대로입니다");
        m.put("Failed: %s; the previous installation is unchanged", "실패: %s. 이전 설치는 그대로입니다");
        KO = Collections.unmodifiableMap(m);
    }

    private final boolean portuguese;
    private final boolean korean;

    private AndroidText(boolean portuguese) {
        this(portuguese, false);
    }

    private AndroidText(boolean portuguese, boolean korean) {
        this.portuguese = portuguese;
        this.korean = korean;
    }

    boolean portuguese() {
        return portuguese;
    }

    /** The text for English `english`; English when it has no translation. */
    String t(String english) {
        if (!portuguese && !korean) return english;
        String text = (korean ? KO : PT_BR).get(english);
        return text != null ? text : english;
    }

    static Map<String, String> portugueseBrazilTable() {
        return PT_BR;
    }

    /** The launcher's rule (LauncherLanguageKey): the game's text language when it is English or Portuguese (Brazil), else
     *  the language last chosen for the launcher. */
    static AndroidText fromSettings(String ini) {
        String game = value(ini, "text_language");
        if (ENGLISH_KEY.equals(game) || PORTUGUESE_BRAZIL_KEY.equals(game)) {
            return PORTUGUESE_BRAZIL_KEY.equals(game) ? PORTUGUESE_BRAZIL : ENGLISH;
        }
        String launcher = value(ini, "launcher_language");
        if (KOREAN_KEY.equals(launcher) || KOREAN_KEY.equals(game)) return KOREAN;
        return PORTUGUESE_BRAZIL_KEY.equals(launcher) ? PORTUGUESE_BRAZIL : ENGLISH;
    }

    /** From `game`/user/dcp.ini; English without one. */
    static AndroidText of(File game) {
        try {
            return fromSettings(new String(Files.readAllBytes(new File(new File(game, "user"), "dcp.ini").toPath()),
                    StandardCharsets.UTF_8));
        } catch (IOException | RuntimeException e) {
            return ENGLISH;
        }
    }

    static AndroidText of(String game) {
        return game == null || game.isEmpty() ? ENGLISH : of(new File(game));
    }

    static String value(String ini, String key) {
        if (ini == null) return "";
        for (String line : ini.split("\n")) {
            int equals = line.indexOf('=');
            if (equals < 0 || !line.substring(0, equals).trim().equals(key)) continue;
            return line.substring(equals + 1).trim();
        }
        return "";
    }
}
