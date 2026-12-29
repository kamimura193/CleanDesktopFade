#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>

typedef struct {
    double idle_seconds;
    int fade_out_ms;
    int fade_in_ms;
    int curve_id;              /* 0=linear, 1=ease-in, 2=ease-out, 3=ease-in-out */
    int fade_icons;            /* 0 or 1 */
    int fade_taskbar;          /* 0 or 1 */
    int poll_ms;
    int start_minimized;       /* 0 or 1 */
    int wake_icons_on_click;     /* 0 or 1 */
    int wake_taskbar_on_click;   /* 0 or 1 */
    int fade_with_windowed_apps; /* 0 or 1 */
    int lang_id;                 /* 0..15 */
} CdfUiConfig;

typedef struct {
    const wchar_t *wnd_title;
    const wchar_t *subtitle;
    const wchar_t *lbl_lang;
    const wchar_t *lbl_idle;
    const wchar_t *lbl_fade_out;
    const wchar_t *lbl_fade_in;
    const wchar_t *lbl_curve;
    const wchar_t *lbl_poll;
    const wchar_t *chk_icons;
    const wchar_t *chk_taskbar;
    const wchar_t *chk_start_min;
    const wchar_t *chk_wake_icons;
    const wchar_t *chk_wake_bar;
    const wchar_t *chk_windowed_apps;
    const wchar_t *autostart_on;
    const wchar_t *autostart_off;
    const wchar_t *btn_restore;
    const wchar_t *btn_exit;
    const wchar_t *status_saved;
    const wchar_t *status_restored;
    const wchar_t *status_paused;
    const wchar_t *status_resumed;
    const wchar_t *status_autostart_on;
    const wchar_t *status_autostart_off;
    const wchar_t *status_autostart_err;
    const wchar_t *tray_tip;
    const wchar_t *menu_open;
    const wchar_t *menu_pause;
    const wchar_t *menu_resume;
    const wchar_t *menu_autostart;
    const wchar_t *menu_restore;
    const wchar_t *menu_exit;
} LangStrings;

#define LANG_COUNT 16

static const LangStrings LANGS[LANG_COUNT] = {
    /* 0: English (en) */
    {
        L"CleanDesktopFade — Settings",
        L"Native Blood v0.0.26 engine  |  Win32 FFI",
        L"Language:",
        L"Idle time before hiding (seconds):",
        L"Fade-out duration (ms):",
        L"Fade-in duration (ms):",
        L"Animation curve:",
        L"Polling interval (ms):",
        L"Hide desktop icons",
        L"Hide taskbar (primary and secondary)",
        L"Start minimized to system tray",
        L"Show desktop icons only on click",
        L"Show taskbar only on click",
        L"Allow fade with windowed apps",
        L"Start with Windows: ENABLED",
        L"Start with Windows: DISABLED",
        L"Restore now",
        L"Exit",
        L"Changes are saved automatically.",
        L"Desktop restored.",
        L"Fade paused.",
        L"Fade resumed.",
        L"Windows startup enabled.",
        L"Windows startup disabled.",
        L"Could not update the Windows Registry.",
        L"CleanDesktopFade (click to configure)",
        L"Open Settings...",
        L"Pause fade",
        L"Resume fade",
        L"Start with Windows",
        L"Restore desktop now",
        L"Exit",
    },
    /* 1: Español (es) */
    {
        L"CleanDesktopFade — Configuración",
        L"Motor nativo Blood v0.0.26  |  Win32 FFI",
        L"Idioma:",
        L"Inactividad antes de ocultar (seg):",
        L"Duración fade de salida (ms):",
        L"Duración fade de entrada (ms):",
        L"Curva de animación:",
        L"Intervalo de sondeo (ms):",
        L"Ocultar iconos del escritorio",
        L"Ocultar barra de tareas",
        L"Iniciar minimizado en la bandeja",
        L"Mostrar iconos solo al hacer clic",
        L"Mostrar barra de tareas solo al clic",
        L"Permitir fade con apps en ventana",
        L"Inicio con Windows: ACTIVADO",
        L"Inicio con Windows: DESACTIVADO",
        L"Restaurar ahora",
        L"Salir",
        L"Los cambios se guardan automáticamente.",
        L"Escritorio restaurado.",
        L"Fade en pausa.",
        L"Fade reanudado.",
        L"Inicio con Windows activado.",
        L"Inicio con Windows desactivado.",
        L"No se pudo modificar el Registro.",
        L"CleanDesktopFade (clic para configurar)",
        L"Abrir configuración...",
        L"Pausar fade",
        L"Reanudar fade",
        L"Iniciar con Windows",
        L"Restaurar escritorio ahora",
        L"Salir",
    },
    /* 2: Français (fr) */
    {
        L"CleanDesktopFade — Paramètres",
        L"Moteur natif Blood v0.0.26  |  Win32 FFI",
        L"Langue :",
        L"Inactivité avant masquage (sec) :",
        L"Durée du fondu sortant (ms) :",
        L"Durée du fondu entrant (ms) :",
        L"Courbe d'animation :",
        L"Intervalle d'analyse (ms) :",
        L"Masquer les icônes du bureau",
        L"Masquer la barre des tâches",
        L"Démarrer réduit dans la zone de notif.",
        L"Afficher les icônes au clic uniquement",
        L"Afficher la barre au clic uniquement",
        L"Fondu avec apps fenêtrées",
        L"Démarrage Windows : ACTIVÉ",
        L"Démarrage Windows : DÉSACTIVÉ",
        L"Restaurer",
        L"Quitter",
        L"Enregistrement automatique actif.",
        L"Bureau restauré.",
        L"Fondu en pause.",
        L"Fondu repris.",
        L"Démarrage Windows activé.",
        L"Démarrage Windows désactivé.",
        L"Impossible de modifier le registre.",
        L"CleanDesktopFade (cliquer pour configurer)",
        L"Ouvrir les paramètres...",
        L"Mettre en pause",
        L"Reprendre",
        L"Démarrer avec Windows",
        L"Restaurer le bureau",
        L"Quitter",
    },
    /* 3: Deutsch (de) */
    {
        L"CleanDesktopFade — Einstellungen",
        L"Natives Blood v0.0.26  |  Win32 FFI",
        L"Sprache:",
        L"Inaktivität vor Ausblenden (Sek):",
        L"Ausblenddauer (ms):",
        L"Einblenddauer (ms):",
        L"Animationskurve:",
        L"Abfrageintervall (ms):",
        L"Desktop-Symbole ausblenden",
        L"Taskleiste ausblenden",
        L"Minimiert im Infobereich starten",
        L"Symbole nur per Klick anzeigen",
        L"Taskleiste nur per Klick anzeigen",
        L"Fade auch bei Fenster-Apps",
        L"Windows-Autostart: AKTIV",
        L"Windows-Autostart: AUS",
        L"Wiederherstellen",
        L"Beenden",
        L"Änderungen werden automatisch gespeichert.",
        L"Desktop wiederhergestellt.",
        L"Fade pausiert.",
        L"Fade fortgesetzt.",
        L"Windows-Autostart aktiviert.",
        L"Windows-Autostart deaktiviert.",
        L"Registrierung konnte nicht geändert werden.",
        L"CleanDesktopFade (Klicken zum Konfigurieren)",
        L"Einstellungen öffnen...",
        L"Fade pausieren",
        L"Fade fortsetzen",
        L"Mit Windows starten",
        L"Desktop wiederherstellen",
        L"Beenden",
    },
    /* 4: Português (pt) */
    {
        L"CleanDesktopFade — Configurações",
        L"Motor nativo Blood v0.0.26  |  Win32 FFI",
        L"Idioma:",
        L"Inatividade antes de ocultar (seg):",
        L"Duração do fade de saída (ms):",
        L"Duração do fade de entrada (ms):",
        L"Curva de animação:",
        L"Intervalo de verificação (ms):",
        L"Ocultar ícones da área de trabalho",
        L"Ocultar barra de tarefas",
        L"Iniciar minimizado na bandeja",
        L"Mostrar ícones apenas ao clicar",
        L"Mostrar barra apenas ao clicar",
        L"Permitir fade com apps em janela",
        L"Iniciar com o Windows: ATIVADO",
        L"Iniciar com o Windows: DESATIVADO",
        L"Restaurar agora",
        L"Sair",
        L"Alterações salvas automaticamente.",
        L"Área de trabalho restaurada.",
        L"Fade pausado.",
        L"Fade retomado.",
        L"Inicialização com Windows ativada.",
        L"Inicialização com Windows desativada.",
        L"Não foi possível atualizar o Registro.",
        L"CleanDesktopFade (clique para configurar)",
        L"Abrir configurações...",
        L"Pausar fade",
        L"Retomar fade",
        L"Iniciar com o Windows",
        L"Restaurar agora",
        L"Sair",
    },
    /* 5: Italiano (it) */
    {
        L"CleanDesktopFade — Impostazioni",
        L"Motore nativo Blood v0.0.26  |  Win32 FFI",
        L"Lingua:",
        L"Inattività prima di nascondere (sec):",
        L"Durata dissolvenza uscita (ms):",
        L"Durata dissolvenza entrata (ms):",
        L"Curva di animazione:",
        L"Intervallo di controllo (ms):",
        L"Nascondi icone del desktop",
        L"Nascondi barra delle applicazioni",
        L"Avvia ridotto nell'area di notifica",
        L"Mostra icone solo al clic",
        L"Mostra barra solo al clic",
        L"Consenti fade con app in finestra",
        L"Avvio con Windows: ATTIVO",
        L"Avvio con Windows: DISATTIVO",
        L"Ripristina ora",
        L"Esci",
        L"Modifiche salvate automaticamente.",
        L"Desktop ripristinato.",
        L"Dissolvenza in pausa.",
        L"Dissolvenza ripresa.",
        L"Avvio con Windows attivato.",
        L"Avvio con Windows disattivato.",
        L"Impossibile aggiornare il Registro.",
        L"CleanDesktopFade (clic per configurare)",
        L"Apri impostazioni...",
        L"Metti in pausa",
        L"Riprendi",
        L"Avvia con Windows",
        L"Ripristina desktop ora",
        L"Esci",
    },
    /* 6: Nederlands (nl) */
    {
        L"CleanDesktopFade — Instellingen",
        L"Native Blood v0.0.26 engine  |  Win32 FFI",
        L"Taal:",
        L"Inactiviteit voor verbergen (sec):",
        L"Fade-out duur (ms):",
        L"Fade-in duur (ms):",
        L"Animatiecurve:",
        L"Controle-interval (ms):",
        L"Bureaubladpictogrammen verbergen",
        L"Taakbalk verbergen",
        L"Geminimaliseerd in systeemvak starten",
        L"Pictogrammen alleen bij klik tonen",
        L"Taakbalk alleen bij klik tonen",
        L"Fade ook bij venster-apps",
        L"Starten met Windows: AAN",
        L"Starten met Windows: UIT",
        L"Nu herstellen",
        L"Afsluiten",
        L"Wijzigingen worden automatisch opgeslagen.",
        L"Bureaublad hersteld.",
        L"Fade gepauzeerd.",
        L"Fade hervat.",
        L"Starten met Windows ingeschakeld.",
        L"Starten met Windows uitgeschakeld.",
        L"Kan register niet bijwerken.",
        L"CleanDesktopFade (klik om in te stellen)",
        L"Instellingen openen...",
        L"Fade pauzeren",
        L"Fade hervatten",
        L"Starten met Windows",
        L"Bureaublad nu herstellen",
        L"Afsluiten",
    },
    /* 7: Polski (pl) */
    {
        L"CleanDesktopFade — Ustawienia",
        L"Natywny silnik Blood v0.0.26  |  Win32 FFI",
        L"Język:",
        L"Bezczynność przed ukryciem (sek):",
        L"Czas zanikania (ms):",
        L"Czas pojawiania (ms):",
        L"Krzywa animacji:",
        L"Interwał sprawdzania (ms):",
        L"Ukryj ikony pulpitu",
        L"Ukryj pasek zadań",
        L"Uruchom zminimalizowany w zasobniku",
        L"Pokaż ikony tylko po kliknięciu",
        L"Pokaż pasek tylko po kliknięciu",
        L"Zanikanie przy aplikacjach w oknie",
        L"Uruchamiaj z Windows: WŁĄCZONE",
        L"Uruchamiaj z Windows: WYŁĄCZONE",
        L"Przywróć teraz",
        L"Zakończ",
        L"Zmiany są zapisywane automatycznie.",
        L"Pulpit przywrócony.",
        L"Wstrzymano efekt.",
        L"Wznowiono efekt.",
        L"Autostart Windows włączony.",
        L"Autostart Windows wyłączony.",
        L"Nie można zaktualizować rejestru.",
        L"CleanDesktopFade (kliknij, aby otworzyć)",
        L"Otwórz ustawienia...",
        L"Wstrzymaj",
        L"Wznów",
        L"Uruchamiaj z Windows",
        L"Przywróć pulpit teraz",
        L"Zakończ",
    },
    /* 8: Русский (ru) */
    {
        L"CleanDesktopFade — Настройки",
        L"Нативный движок Blood v0.0.26  |  Win32 FFI",
        L"Язык:",
        L"Бездействие до скрытия (сек):",
        L"Длительность исчезновения (мс):",
        L"Длительность появления (мс):",
        L"Кривая анимации:",
        L"Интервал опроса (мс):",
        L"Скрывать значки рабочего стола",
        L"Скрывать панель задач",
        L"Запускать свернутым в трее",
        L"Показывать значки только по клику",
        L"Показывать панель только по клику",
        L"Скрывать при окнах (не на весь экран)",
        L"Запуск с Windows: ВКЛ",
        L"Запуск с Windows: ВЫКЛ",
        L"Восстановить",
        L"Выход",
        L"Изменения сохраняются автоматически.",
        L"Рабочий стол восстановлен.",
        L"Пауза.",
        L"Возобновлено.",
        L"Автозапуск Windows включён.",
        L"Автозапуск Windows выключен.",
        L"Не удалось изменить реестр.",
        L"CleanDesktopFade (нажмите для настройки)",
        L"Открыть настройки...",
        L"Пауза",
        L"Возобновить",
        L"Запускать с Windows",
        L"Восстановить сейчас",
        L"Выход",
    },
    /* 9: Türkçe (tr) */
    {
        L"CleanDesktopFade — Ayarlar",
        L"Yerel Blood v0.0.26 motoru  |  Win32 FFI",
        L"Dil:",
        L"Gizlemeden önce bekleme (sn):",
        L"Kaybolma süresi (ms):",
        L"Görünme süresi (ms):",
        L"Animasyon eğrisi:",
        L"Kontrol aralığı (ms):",
        L"Masaüstü simgelerini gizle",
        L"Görev çubuğunu gizle",
        L"Sistem tepsisinde küçültülmüş başlat",
        L"Simgeleri yalnızca tıklamayla göster",
        L"Görev çubuğunu tıklamayla göster",
        L"Pencereli uygulamalarda da gizle",
        L"Windows ile başlat: AÇIK",
        L"Windows ile başlat: KAPALI",
        L"Şimdi geri yükle",
        L"Çıkış",
        L"Değişiklikler otomatik kaydedilir.",
        L"Masaüstü geri yüklendi.",
        L"Efekt duraklatıldı.",
        L"Efekt devam ediyor.",
        L"Windows başlangıcı açıldı.",
        L"Windows başlangıcı kapatıldı.",
        L"Kayıt defteri güncellenemedi.",
        L"CleanDesktopFade (ayarlar için tıklayın)",
        L"Ayarları aç...",
        L"Duraklat",
        L"Devam et",
        L"Windows ile başlat",
        L"Şimdi geri yükle",
        L"Çıkış",
    },
    /* 10: Svenska (sv) */
    {
        L"CleanDesktopFade — Inställningar",
        L"Inbyggd Blood v0.0.26-motor  |  Win32 FFI",
        L"Språk:",
        L"Inaktivitet innan döljning (sek):",
        L"Uttoning (ms):",
        L"Intoning (ms):",
        L"Animationskurva:",
        L"Avsökningsintervall (ms):",
        L"Dölj skrivbordsikoner",
        L"Dölj aktivitetsfält",
        L"Starta minimerad i systemfältet",
        L"Visa ikoner endast vid klick",
        L"Visa aktivitetsfält endast vid klick",
        L"Tona även med fönsterappar",
        L"Starta med Windows: PÅ",
        L"Starta med Windows: AV",
        L"Återställ nu",
        L"Avsluta",
        L"Ändringar sparas automatiskt.",
        L"Skrivbordet återställt.",
        L"Fade pausad.",
        L"Fade återupptagen.",
        L"Windows-autostart aktiverad.",
        L"Windows-autostart inaktiverad.",
        L"Kunde inte uppdatera registret.",
        L"CleanDesktopFade (klicka för att konfigurera)",
        L"Öppna inställningar...",
        L"Pausa fade",
        L"Återuppta fade",
        L"Starta med Windows",
        L"Återställ nu",
        L"Avsluta",
    },
    /* 11: 中文 (zh) */
    {
        L"CleanDesktopFade — 设置",
        L"原生 Blood v0.0.26 引擎  |  Win32 FFI",
        L"语言：",
        L"隐藏前空闲时间（秒）：",
        L"淡出时长（毫秒）：",
        L"淡入时长（毫秒）：",
        L"动画曲线：",
        L"轮询间隔（毫秒）：",
        L"隐藏桌面图标",
        L"隐藏任务栏（主屏和副屏）",
        L"启动时最小化到系统托盘",
        L"仅点击时显示桌面图标",
        L"仅点击时显示任务栏",
        L"窗口化应用时也隐藏",
        L"开机自启动：已开启",
        L"开机自启动：已关闭",
        L"立即恢复",
        L"退出",
        L"更改会自动保存。",
        L"桌面已恢复。",
        L"已暂停淡出。",
        L"已恢复淡出。",
        L"已开启开机自启动。",
        L"已关闭开机自启动。",
        L"无法更新注册表。",
        L"CleanDesktopFade（点击打开设置）",
        L"打开设置...",
        L"暂停",
        L"恢复",
        L"开机自启动",
        L"立即恢复桌面",
        L"退出",
    },
    /* 12: 日本語 (ja) */
    {
        L"CleanDesktopFade — 設定",
        L"ネイティブ Blood v0.0.26  |  Win32 FFI",
        L"言語：",
        L"非表示までの待機時間（秒）：",
        L"フェードアウト時間（ms）：",
        L"フェードイン時間（ms）：",
        L"アニメーション曲線：",
        L"監視間隔（ms）：",
        L"デスクトップアイコンを隠す",
        L"タスクバーを隠す",
        L"トレイに最小化して起動",
        L"クリック時のみアイコン表示",
        L"クリック時のみタスクバー表示",
        L"ウィンドウ表示中も隠す",
        L"Windows起動時に実行：有効",
        L"Windows起動時に実行：無効",
        L"今すぐ復元",
        L"終了",
        L"変更は自動的に保存されます。",
        L"デスクトップを復元しました。",
        L"一時停止中。",
        L"再開しました。",
        L"自動起動を有効にしました。",
        L"自動起動を無効にしました。",
        L"レジストリを更新できませんでした。",
        L"CleanDesktopFade（クリックで設定）",
        L"設定を開く...",
        L"一時停止",
        L"再開",
        L"Windows起動時に実行",
        L"今すぐ復元",
        L"終了",
    },
    /* 13: 한국어 (ko) */
    {
        L"CleanDesktopFade — 설정",
        L"네이티브 Blood v0.0.26 엔진  |  Win32 FFI",
        L"언어:",
        L"숨기기 전 유휴 시간(초):",
        L"페이드 아웃 시간(ms):",
        L"페이드 인 시간(ms):",
        L"애니메이션 곡선:",
        L"폴링 간격(ms):",
        L"바탕화면 아이콘 숨기기",
        L"작업 표시줄 숨기기",
        L"시스템 트레이로 최소화 시작",
        L"클릭 시에만 아이콘 표시",
        L"클릭 시에만 작업 표시줄 표시",
        L"창 모드 앱 실행 중에도 숨기기",
        L"Windows 시작 시 실행: 켜짐",
        L"Windows 시작 시 실행: 꺼짐",
        L"지금 복원",
        L"종료",
        L"변경 사항이 자동으로 저장됩니다.",
        L"바탕화면이 복원되었습니다.",
        L"일시 중지됨.",
        L"다시 시작됨.",
        L"자동 실행이 활성화되었습니다.",
        L"자동 실행이 비활성화되었습니다.",
        L"레지스트리를 업데이트할 수 없습니다.",
        L"CleanDesktopFade (클릭하여 설정)",
        L"설정 열기...",
        L"일시 중지",
        L"다시 시작",
        L"Windows 시작 시 실행",
        L"지금 복원",
        L"종료",
    },
    /* 14: Bahasa Indonesia (id) */
    {
        L"CleanDesktopFade — Pengaturan",
        L"Mesin asli Blood v0.0.26  |  Win32 FFI",
        L"Bahasa:",
        L"Waktu diam sebelum sembunyi (dtk):",
        L"Durasi fade-out (ms):",
        L"Durasi fade-in (ms):",
        L"Kurva animasi:",
        L"Interval pemantauan (ms):",
        L"Sembunyikan ikon desktop",
        L"Sembunyikan taskbar",
        L"Mulai diminimalkan ke tray",
        L"Tampilkan ikon hanya saat klik",
        L"Tampilkan taskbar hanya saat klik",
        L"Sembunyikan juga saat app berjendela",
        L"Mulai bersama Windows: AKTIF",
        L"Mulai bersama Windows: NONAKTIF",
        L"Pulihkan sekarang",
        L"Keluar",
        L"Perubahan disimpan otomatis.",
        L"Desktop dipulihkan.",
        L"Fade dijeda.",
        L"Fade dilanjutkan.",
        L"Startup Windows diaktifkan.",
        L"Startup Windows dinonaktifkan.",
        L"Gagal memperbarui Registri.",
        L"CleanDesktopFade (klik untuk mengatur)",
        L"Buka pengaturan...",
        L"Jeda fade",
        L"Lanjutkan fade",
        L"Mulai bersama Windows",
        L"Pulihkan sekarang",
        L"Keluar",
    },
    /* 15: العربية (ar) */
    {
        L"CleanDesktopFade — الإعدادات",
        L"محرك Blood v0.0.26 الأصلي  |  Win32 FFI",
        L"اللغة:",
        L"وقت الخمول قبل الإخفاء (ث):",
        L"مدة التلاشي للخارج (مللي ث):",
        L"مدة الظهور (مللي ث):",
        L"منحنى الحركة:",
        L"فاصل الفحص (مللي ث):",
        L"إخفاء أيقونات سطح المكتب",
        L"إخفاء شريط المهام",
        L"البدء مصغّراً في شريط النظام",
        L"إظهار الأيقونات عند النقر فقط",
        L"إظهار شريط المهام عند النقر فقط",
        L"الإخفاء أيضاً مع التطبيقات بنافذة",
        L"التشغيل مع Windows: مفعّل",
        L"التشغيل مع Windows: معطّل",
        L"استعادة الآن",
        L"خروج",
        L"يتم حفظ التغييرات تلقائياً.",
        L"تمت استعادة سطح المكتب.",
        L"تم إيقاف التلاشي مؤقتاً.",
        L"تم استئناف التلاشي.",
        L"تم تفعيل التشغيل التلقائي.",
        L"تم تعطيل التشغيل التلقائي.",
        L"تعذّر تحديث السجل.",
        L"CleanDesktopFade (انقر للإعدادات)",
        L"فتح الإعدادات...",
        L"إيقاف مؤقت",
        L"استئناف",
        L"التشغيل مع Windows",
        L"استعادة الآن",
        L"خروج",
    },
};

#define CDF_EVENT_NONE    0
#define CDF_EVENT_SAVE    1
#define CDF_EVENT_RESTORE 2
#define CDF_EVENT_PAUSE   3
#define CDF_EVENT_EXIT    4

#define WM_CDF_TRAY (WM_USER + 101)

/* Control IDs */
#define IDC_IDLE_SEC               1001
#define IDC_FADE_OUT               1002
#define IDC_FADE_IN                1003
#define IDC_CURVE                  1004
#define IDC_POLL_MS                1005
#define IDC_CHK_ICONS              1006
#define IDC_CHK_TASKBAR            1007
#define IDC_CHK_START_MIN          1008
#define IDC_CHK_WAKE_ICONS_CLICK   1015
#define IDC_CHK_WAKE_TASKBAR_CLICK 1016
#define IDC_CHK_WINDOWED_APPS      1018
#define IDC_BTN_AUTOSTART          1009
#define IDC_BTN_RESTORE            1012
#define IDC_BTN_EXIT               1013
#define IDC_STATUS_LABEL           1014
#define IDC_COMBO_LANG             1017

/* Tray menu IDs */
#define IDM_OPEN            2001
#define IDM_PAUSE           2002
#define IDM_AUTOSTART       2003
#define IDM_RESTORE         2004
#define IDM_EXIT            2005

static const wchar_t *RUN_REG_KEY = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static const wchar_t *RUN_VAL_NAME = L"CleanDesktopFadeEco";
static const wchar_t *WND_CLASS = L"CleanDesktopFadeEcoSettingsWnd";

static HWND g_hwnd = NULL;
static HANDLE g_single_mutex = NULL;
static HICON g_icon = NULL;
static HFONT g_font = NULL;
static HFONT g_font_bold = NULL;
static HBRUSH g_bg_brush = NULL;
static NOTIFYICONDATAW g_nid;
static int g_tray_added = 0;
static int g_controls_built = 0;

/* Cached desktop/taskbar HWNDs for zero-overhead fade frames */
static HWND g_cached_icons = NULL;
static HWND g_cached_bar = NULL;
static HWND g_cached_sec = NULL;

static CdfUiConfig g_cfg;
static int g_event = CDF_EVENT_NONE;
static int g_paused = 0;
static int g_populating = 1;
static int g_ui_ready = 0;

static HWND g_lbl_subtitle = NULL;
static HWND g_lbl_lang = NULL;
static HWND g_combo_lang = NULL;
static HWND g_lbl_idle = NULL;
static HWND g_edit_idle = NULL;
static HWND g_lbl_fade_out = NULL;
static HWND g_edit_fade_out = NULL;
static HWND g_lbl_fade_in = NULL;
static HWND g_edit_fade_in = NULL;
static HWND g_lbl_curve = NULL;
static HWND g_combo_curve = NULL;
static HWND g_lbl_poll = NULL;
static HWND g_edit_poll = NULL;
static HWND g_chk_icons = NULL;
static HWND g_chk_taskbar = NULL;
static HWND g_chk_start_min = NULL;
static HWND g_chk_wake_icons_click = NULL;
static HWND g_chk_wake_taskbar_click = NULL;
static HWND g_chk_windowed_apps = NULL;
static HWND g_btn_autostart = NULL;
static HWND g_btn_restore = NULL;
static HWND g_btn_exit = NULL;
static HWND g_lbl_status = NULL;

static const LangStrings *cur_lang(void) {
    int id = g_cfg.lang_id;
    if (id < 0 || id >= LANG_COUNT) id = 0;
    return &LANGS[id];
}

static int is_autostart_enabled(void) {
    HKEY hkey = NULL;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, RUN_REG_KEY, 0, KEY_READ, &hkey) != ERROR_SUCCESS) {
        return 0;
    }
    DWORD type = 0;
    DWORD size = 0;
    LONG rc = RegQueryValueExW(hkey, RUN_VAL_NAME, NULL, &type, NULL, &size);
    RegCloseKey(hkey);
    return (rc == ERROR_SUCCESS && type == REG_SZ && size > 0);
}

static int set_autostart_enabled(int enable) {
    HKEY hkey = NULL;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, RUN_REG_KEY, 0, KEY_SET_VALUE, &hkey) != ERROR_SUCCESS) {
        return 0;
    }
    LONG rc = ERROR_SUCCESS;
    if (enable) {
        wchar_t exe_path[MAX_PATH];
        wchar_t cmd[MAX_PATH + 32];
        DWORD n = GetModuleFileNameW(NULL, exe_path, MAX_PATH);
        if (n == 0 || n >= MAX_PATH) {
            RegCloseKey(hkey);
            return 0;
        }
        swprintf(cmd, sizeof(cmd) / sizeof(cmd[0]), L"\"%s\" --minimized", exe_path);
        DWORD bytes = (DWORD)((wcslen(cmd) + 1) * sizeof(wchar_t));
        rc = RegSetValueExW(hkey, RUN_VAL_NAME, 0, REG_SZ, (const BYTE *)cmd, bytes);
    } else {
        rc = RegDeleteValueW(hkey, RUN_VAL_NAME);
        if (rc == ERROR_FILE_NOT_FOUND) {
            rc = ERROR_SUCCESS;
        }
    }
    RegCloseKey(hkey);
    return rc == ERROR_SUCCESS;
}

static void update_autostart_button(void) {
    if (!g_btn_autostart) return;
    const LangStrings *L = cur_lang();
    SetWindowTextW(g_btn_autostart, is_autostart_enabled() ? L->autostart_on : L->autostart_off);
}

static void set_status(const wchar_t *msg) {
    if (g_lbl_status) {
        SetWindowTextW(g_lbl_status, msg);
    }
}

static void apply_language(void) {
    const LangStrings *L = cur_lang();
    if (g_hwnd) SetWindowTextW(g_hwnd, L->wnd_title);
    if (g_lbl_subtitle) SetWindowTextW(g_lbl_subtitle, L->subtitle);
    if (g_lbl_lang) SetWindowTextW(g_lbl_lang, L->lbl_lang);
    if (g_lbl_idle) SetWindowTextW(g_lbl_idle, L->lbl_idle);
    if (g_lbl_fade_out) SetWindowTextW(g_lbl_fade_out, L->lbl_fade_out);
    if (g_lbl_fade_in) SetWindowTextW(g_lbl_fade_in, L->lbl_fade_in);
    if (g_lbl_curve) SetWindowTextW(g_lbl_curve, L->lbl_curve);
    if (g_lbl_poll) SetWindowTextW(g_lbl_poll, L->lbl_poll);
    if (g_chk_icons) SetWindowTextW(g_chk_icons, L->chk_icons);
    if (g_chk_taskbar) SetWindowTextW(g_chk_taskbar, L->chk_taskbar);
    if (g_chk_start_min) SetWindowTextW(g_chk_start_min, L->chk_start_min);
    if (g_chk_wake_icons_click) SetWindowTextW(g_chk_wake_icons_click, L->chk_wake_icons);
    if (g_chk_wake_taskbar_click) SetWindowTextW(g_chk_wake_taskbar_click, L->chk_wake_bar);
    if (g_chk_windowed_apps) SetWindowTextW(g_chk_windowed_apps, L->chk_windowed_apps);
    if (g_btn_restore) SetWindowTextW(g_btn_restore, L->btn_restore);
    if (g_btn_exit) SetWindowTextW(g_btn_exit, L->btn_exit);
    update_autostart_button();
    set_status(L->status_saved);
    if (g_tray_added) {
        wcscpy_s(g_nid.szTip, sizeof(g_nid.szTip) / sizeof(g_nid.szTip[0]), L->tray_tip);
        Shell_NotifyIconW(NIM_MODIFY, &g_nid);
    }
}

/* Safe alpha helper: skips redundant syscalls and never calls SW_HIDE. */
void cdf_set_alpha_safe(unsigned long long hwnd_raw, unsigned char alpha) {
    HWND hwnd = (HWND)(ULONG_PTR)hwnd_raw;
    if (!hwnd) return;
    LONG_PTR st = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (alpha >= 255) {
        if (st & WS_EX_LAYERED) {
            SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, st & ~WS_EX_LAYERED);
            ShowWindow(hwnd, SW_SHOW);
            RedrawWindow(hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW | RDW_FRAME);
        }
    } else {
        if (!(st & WS_EX_LAYERED)) {
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, st | WS_EX_LAYERED);
        }
        SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
    }
}

static HWND find_desktop_icons_w(void) {
    if (g_cached_icons && IsWindow(g_cached_icons)) {
        return g_cached_icons;
    }
    g_cached_icons = NULL;
    HWND progman = FindWindowW(L"Progman", NULL);
    if (progman) {
        HWND dv = FindWindowExW(progman, NULL, L"SHELLDLL_DefView", NULL);
        if (dv) {
            HWND lv = FindWindowExW(dv, NULL, L"SysListView32", NULL);
            if (lv) { g_cached_icons = lv; return lv; }
        }
    }
    HWND worker = NULL;
    while ((worker = FindWindowExW(NULL, worker, L"WorkerW", NULL)) != NULL) {
        HWND dv = FindWindowExW(worker, NULL, L"SHELLDLL_DefView", NULL);
        if (dv) {
            HWND lv = FindWindowExW(dv, NULL, L"SysListView32", NULL);
            if (lv) { g_cached_icons = lv; return lv; }
        }
    }
    return NULL;
}

unsigned long long cdf_get_icons_hwnd(void) {
    return (unsigned long long)(ULONG_PTR)find_desktop_icons_w();
}

unsigned long long cdf_get_primary_bar_hwnd(void) {
    if (g_cached_bar && IsWindow(g_cached_bar)) {
        return (unsigned long long)(ULONG_PTR)g_cached_bar;
    }
    g_cached_bar = FindWindowW(L"Shell_TrayWnd", NULL);
    return (unsigned long long)(ULONG_PTR)g_cached_bar;
}

unsigned long long cdf_get_secondary_bar_hwnd(void) {
    if (g_cached_sec && IsWindow(g_cached_sec)) {
        return (unsigned long long)(ULONG_PTR)g_cached_sec;
    }
    g_cached_sec = FindWindowW(L"Shell_SecondaryTrayWnd", NULL);
    return (unsigned long long)(ULONG_PTR)g_cached_sec;
}

void cdf_restore_all_safe(void) {
    HWND icons = find_desktop_icons_w();
    if (icons) cdf_set_alpha_safe((unsigned long long)(ULONG_PTR)icons, 255);

    unsigned long long bar = cdf_get_primary_bar_hwnd();
    if (bar) cdf_set_alpha_safe(bar, 255);

    HWND sec = NULL;
    while ((sec = FindWindowExW(NULL, sec, L"Shell_SecondaryTrayWnd", NULL)) != NULL) {
        cdf_set_alpha_safe((unsigned long long)(ULONG_PTR)sec, 255);
    }
}

/* Returns 1 if any real application window is currently visible (windowed or fullscreen). */
static BOOL CALLBACK enum_app_windows_proc(HWND hwnd, LPARAM lp) {
    if (hwnd == g_hwnd || hwnd == GetShellWindow()) return TRUE;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return TRUE;
    }

    if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return TRUE;
    if (GetWindowTextLengthW(hwnd) <= 0) return TRUE;

    wchar_t cls[64];
    cls[0] = L'\0';
    GetClassNameW(hwnd, cls, 64);
    if (wcscmp(cls, L"Progman") == 0 ||
        wcscmp(cls, L"WorkerW") == 0 ||
        wcscmp(cls, L"Shell_TrayWnd") == 0 ||
        wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
        wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
        wcscmp(cls, L"NotifyIconOverflowWindow") == 0 ||
        wcscmp(cls, L"IME") == 0 ||
        wcscmp(cls, L"MSCTFIME UI") == 0) {
        return TRUE;
    }

    RECT rc;
    if (!GetWindowRect(hwnd, &rc)) return TRUE;
    if ((rc.right - rc.left) < 80 || (rc.bottom - rc.top) < 80) return TRUE;

    *(int *)lp = 1;
    return FALSE;
}

int cdf_has_visible_app_window(void) {
    int found = 0;
    EnumWindows(enum_app_windows_proc, (LPARAM)&found);
    return found;
}

static BOOL CALLBACK enum_max_or_fs_proc(HWND hwnd, LPARAM lp) {
    if (hwnd == g_hwnd || hwnd == GetShellWindow()) return TRUE;
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return TRUE;
    }

    if (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return TRUE;
    if (GetWindowTextLengthW(hwnd) <= 0) return TRUE;

    wchar_t cls[64];
    cls[0] = L'\0';
    GetClassNameW(hwnd, cls, 64);
    if (wcscmp(cls, L"Progman") == 0 ||
        wcscmp(cls, L"WorkerW") == 0 ||
        wcscmp(cls, L"Shell_TrayWnd") == 0 ||
        wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
        wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
        wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0 ||
        wcscmp(cls, L"NotifyIconOverflowWindow") == 0 ||
        wcscmp(cls, L"IME") == 0 ||
        wcscmp(cls, L"MSCTFIME UI") == 0) {
        return TRUE;
    }

    if (IsZoomed(hwnd)) {
        *(int *)lp = 1;
        return FALSE;
    }

    RECT rc;
    if (GetWindowRect(hwnd, &rc)) {
        HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi;
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi)) {
            if (rc.left <= mi.rcMonitor.left && rc.top <= mi.rcMonitor.top &&
                rc.right >= mi.rcMonitor.right && rc.bottom >= mi.rcMonitor.bottom) {
                *(int *)lp = 1;
                return FALSE;
            }
        }
    }
    return TRUE;
}

int cdf_has_maximized_or_fullscreen_app(void) {
    int found = 0;
    EnumWindows(enum_max_or_fs_proc, (LPARAM)&found);
    return found;
}

int cdf_mouse_button_down(void) {
    return ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) ||
            (GetAsyncKeyState(VK_RBUTTON) & 0x8000) ||
            (GetAsyncKeyState(VK_MBUTTON) & 0x8000)) ? 1 : 0;
}

/* Ensure current working directory is the folder containing CleanDesktopFade.exe. */
void cdf_fix_working_dir(void) {
    wchar_t exe_path[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, exe_path, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return;
    wchar_t *slash = wcsrchr(exe_path, L'\\');
    if (slash) {
        *slash = L'\0';
        SetCurrentDirectoryW(exe_path);
    }
}

/* Crisp 32x32 fading-squares icon generated in memory (zero external .ico dependency) */
static HICON create_app_icon(void) {
    const int size = 32;
    BITMAPV5HEADER bi;
    ZeroMemory(&bi, sizeof(bi));
    bi.bV5Size = sizeof(bi);
    bi.bV5Width = size;
    bi.bV5Height = -size;
    bi.bV5Planes = 1;
    bi.bV5BitCount = 32;
    bi.bV5Compression = BI_BITFIELDS;
    bi.bV5RedMask = 0x00FF0000;
    bi.bV5GreenMask = 0x0000FF00;
    bi.bV5BlueMask = 0x000000FF;
    bi.bV5AlphaMask = 0xFF000000;

    DWORD *bits = NULL;
    HDC hdc = GetDC(NULL);
    HBITMAP hbm_color = CreateDIBSection(hdc, (BITMAPINFO *)&bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    ReleaseDC(NULL, hdc);
    HBITMAP hbm_mask = CreateBitmap(size, size, 1, 1, NULL);

    if (!hbm_color || !bits) {
        if (hbm_color) DeleteObject(hbm_color);
        if (hbm_mask) DeleteObject(hbm_mask);
        return LoadIconW(NULL, IDI_APPLICATION);
    }

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int dx = (x < 4) ? 4 - x : (x >= size - 4) ? x - (size - 5) : 0;
            int dy = (y < 4) ? 4 - y : (y >= size - 4) ? y - (size - 5) : 0;
            if (dx * dx + dy * dy <= 16) {
                BYTE r = 28, g = 34, b = 46;
                if (y >= 24 && y <= 27 && x >= 5 && x <= 26) {
                    int t = x - 5;
                    BYTE a = (BYTE)(240 - t * 6);
                    r = (BYTE)(56 * a / 255 + r * (255 - a) / 255);
                    g = (BYTE)(189 * a / 255 + g * (255 - a) / 255);
                    b = (BYTE)(248 * a / 255 + b * (255 - a) / 255);
                }
                int icon1 = (x >= 7 && x <= 12 && y >= 7 && y <= 12);
                int icon2 = (x >= 18 && x <= 23 && y >= 7 && y <= 12);
                int icon3 = (x >= 7 && x <= 12 && y >= 16 && y <= 21);
                int icon4 = (x >= 18 && x <= 23 && y >= 16 && y <= 21);
                if (icon1) { r = 248; g = 250; b = 252; }
                else if (icon2) { r = 148; g = 197; b = 235; }
                else if (icon3) { r = 100; g = 160; b = 210; }
                else if (icon4) { r = 56; g = 90; b = 128; }
                bits[y * size + x] = 0xFF000000 | ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b;
            } else {
                bits[y * size + x] = 0x00000000;
            }
        }
    }

    ICONINFO ii;
    ZeroMemory(&ii, sizeof(ii));
    ii.fIcon = TRUE;
    ii.hbmMask = hbm_mask;
    ii.hbmColor = hbm_color;
    HICON hicon = CreateIconIndirect(&ii);
    DeleteObject(hbm_color);
    DeleteObject(hbm_mask);
    return hicon ? hicon : LoadIconW(NULL, IDI_APPLICATION);
}

static void populate_controls_from_cfg(void) {
    g_populating = 1;
    wchar_t buf[64];

    int lid = g_cfg.lang_id;
    if (lid < 0 || lid >= LANG_COUNT) lid = 0;
    SendMessageW(g_combo_lang, CB_SETCURSEL, (WPARAM)lid, 0);

    swprintf(buf, 64, L"%.1f", g_cfg.idle_seconds);
    SetWindowTextW(g_edit_idle, buf);

    swprintf(buf, 64, L"%d", g_cfg.fade_out_ms);
    SetWindowTextW(g_edit_fade_out, buf);

    swprintf(buf, 64, L"%d", g_cfg.fade_in_ms);
    SetWindowTextW(g_edit_fade_in, buf);

    int cid = g_cfg.curve_id;
    if (cid < 0 || cid > 3) cid = 3;
    SendMessageW(g_combo_curve, CB_SETCURSEL, (WPARAM)cid, 0);

    swprintf(buf, 64, L"%d", g_cfg.poll_ms);
    SetWindowTextW(g_edit_poll, buf);

    SendMessageW(g_chk_icons, BM_SETCHECK, g_cfg.fade_icons ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g_chk_taskbar, BM_SETCHECK, g_cfg.fade_taskbar ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g_chk_start_min, BM_SETCHECK, g_cfg.start_minimized ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g_chk_wake_icons_click, BM_SETCHECK, g_cfg.wake_icons_on_click ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g_chk_wake_taskbar_click, BM_SETCHECK, g_cfg.wake_taskbar_on_click ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(g_chk_windowed_apps, BM_SETCHECK, g_cfg.fade_with_windowed_apps ? BST_CHECKED : BST_UNCHECKED, 0);
    apply_language();
    g_populating = 0;
}

static void read_controls_into_cfg(int refresh_edits) {
    wchar_t buf[64];

    int lid = (int)SendMessageW(g_combo_lang, CB_GETCURSEL, 0, 0);
    if (lid < 0 || lid >= LANG_COUNT) lid = 0;
    g_cfg.lang_id = lid;

    GetWindowTextW(g_edit_idle, buf, 64);
    for (int i = 0; buf[i]; i++) {
        if (buf[i] == L',') buf[i] = L'.';
    }
    double idle = _wtof(buf);
    if (idle < 1.0) idle = 1.0;
    if (idle > 3600.0) idle = 3600.0;
    g_cfg.idle_seconds = idle;

    GetWindowTextW(g_edit_fade_out, buf, 64);
    int fout = _wtoi(buf);
    if (fout < 0) fout = 0;
    if (fout > 10000) fout = 10000;
    g_cfg.fade_out_ms = fout;

    GetWindowTextW(g_edit_fade_in, buf, 64);
    int fin = _wtoi(buf);
    if (fin < 0) fin = 0;
    if (fin > 10000) fin = 10000;
    g_cfg.fade_in_ms = fin;

    int sel = (int)SendMessageW(g_combo_curve, CB_GETCURSEL, 0, 0);
    if (sel < 0 || sel > 3) sel = 3;
    g_cfg.curve_id = sel;

    GetWindowTextW(g_edit_poll, buf, 64);
    int poll = _wtoi(buf);
    if (poll < 16) poll = 16;
    if (poll > 1000) poll = 1000;
    g_cfg.poll_ms = poll;

    g_cfg.fade_icons = (SendMessageW(g_chk_icons, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_cfg.fade_taskbar = (SendMessageW(g_chk_taskbar, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_cfg.start_minimized = (SendMessageW(g_chk_start_min, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_cfg.wake_icons_on_click = (SendMessageW(g_chk_wake_icons_click, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_cfg.wake_taskbar_on_click = (SendMessageW(g_chk_wake_taskbar_click, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;
    g_cfg.fade_with_windowed_apps = (SendMessageW(g_chk_windowed_apps, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 1 : 0;

    if (refresh_edits) {
        populate_controls_from_cfg();
    }
}

static void auto_save(int refresh_edits) {
    if (!g_ui_ready || g_populating) return;
    read_controls_into_cfg(refresh_edits);
    g_event = CDF_EVENT_SAVE;
    set_status(cur_lang()->status_saved);
}

void cdf_trim_memory(void) {
    SetProcessWorkingSetSize(GetCurrentProcess(), (SIZE_T)-1, (SIZE_T)-1);
}

static void build_controls(HWND hwnd);

static void ensure_controls_built(void) {
    if (g_controls_built || !g_hwnd) return;
    INITCOMMONCONTROLSEX icc;
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icc);
    build_controls(g_hwnd);
    g_controls_built = 1;
    g_ui_ready = 1;
}

static void show_settings_window(void) {
    if (!g_hwnd) return;
    ensure_controls_built();
    update_autostart_button();
    ShowWindow(g_hwnd, SW_SHOW);
    ShowWindow(g_hwnd, SW_RESTORE);
    SetForegroundWindow(g_hwnd);
}

static void hide_to_tray(void) {
    if (!g_hwnd) return;
    ShowWindow(g_hwnd, SW_HIDE);
    cdf_trim_memory();
}

static void show_tray_menu(HWND hwnd) {
    POINT pt;
    GetCursorPos(&pt);
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    const LangStrings *L = cur_lang();

    AppendMenuW(menu, MF_STRING, IDM_OPEN, L->menu_open);
    AppendMenuW(menu, MF_STRING | (g_paused ? MF_CHECKED : 0), IDM_PAUSE,
                g_paused ? L->menu_resume : L->menu_pause);
    AppendMenuW(menu, MF_STRING | (is_autostart_enabled() ? MF_CHECKED : 0), IDM_AUTOSTART,
                L->menu_autostart);
    AppendMenuW(menu, MF_STRING, IDM_RESTORE, L->menu_restore);
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, IDM_EXIT, L->menu_exit);

    SetForegroundWindow(hwnd);
    TrackPopupMenu(menu, TPM_BOTTOMALIGN | TPM_LEFTALIGN | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, NULL);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
}

static HWND add_ctrl(const wchar_t *cls, const wchar_t *text, DWORD style, DWORD ex_style,
                     int x, int y, int w, int h, HWND parent, int id, HFONT font) {
    HWND ctrl = CreateWindowExW(ex_style, cls, text, WS_CHILD | WS_VISIBLE | style,
                                x, y, w, h, parent, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    if (ctrl && font) {
        SendMessageW(ctrl, WM_SETFONT, (WPARAM)font, TRUE);
    }
    return ctrl;
}

static void build_controls(HWND hwnd) {
    g_font = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                         CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    g_font_bold = CreateFontW(-16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    add_ctrl(L"STATIC", L"CleanDesktopFade", SS_LEFT, 0, 20, 16, 360, 24, hwnd, 0, g_font_bold);
    g_lbl_subtitle = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, 40, 360, 20, hwnd, 0, g_font);

    int y = 72;
    g_lbl_lang = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, y + 3, 200, 22, hwnd, 0, g_font);
    g_combo_lang = add_ctrl(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL, 0, 230, y, 150, 260, hwnd, IDC_COMBO_LANG, g_font);
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"English");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Español");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Français");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Deutsch");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Português");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Italiano");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Nederlands");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Polski");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Русский");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Türkçe");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Svenska");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"中文");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"日本語");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"한국어");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"Bahasa Indonesia");
    SendMessageW(g_combo_lang, CB_ADDSTRING, 0, (LPARAM)L"العربية");

    y += 34;
    g_lbl_idle = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, y + 3, 250, 22, hwnd, 0, g_font);
    g_edit_idle = add_ctrl(L"EDIT", L"3.0", ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 280, y, 100, 25, hwnd, IDC_IDLE_SEC, g_font);

    y += 34;
    g_lbl_fade_out = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, y + 3, 250, 22, hwnd, 0, g_font);
    g_edit_fade_out = add_ctrl(L"EDIT", L"600", ES_NUMBER | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 280, y, 100, 25, hwnd, IDC_FADE_OUT, g_font);

    y += 34;
    g_lbl_fade_in = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, y + 3, 250, 22, hwnd, 0, g_font);
    g_edit_fade_in = add_ctrl(L"EDIT", L"250", ES_NUMBER | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 280, y, 100, 25, hwnd, IDC_FADE_IN, g_font);

    y += 34;
    g_lbl_curve = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, y + 3, 200, 22, hwnd, 0, g_font);
    g_combo_curve = add_ctrl(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL, 0, 230, y, 150, 140, hwnd, IDC_CURVE, g_font);
    SendMessageW(g_combo_curve, CB_ADDSTRING, 0, (LPARAM)L"linear");
    SendMessageW(g_combo_curve, CB_ADDSTRING, 0, (LPARAM)L"ease-in");
    SendMessageW(g_combo_curve, CB_ADDSTRING, 0, (LPARAM)L"ease-out");
    SendMessageW(g_combo_curve, CB_ADDSTRING, 0, (LPARAM)L"ease-in-out");

    y += 34;
    g_lbl_poll = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, y + 3, 250, 22, hwnd, 0, g_font);
    g_edit_poll = add_ctrl(L"EDIT", L"50", ES_NUMBER | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 280, y, 100, 25, hwnd, IDC_POLL_MS, g_font);

    y += 38;
    g_chk_icons = add_ctrl(L"BUTTON", L"", BS_AUTOCHECKBOX, 0, 20, y, 360, 22, hwnd, IDC_CHK_ICONS, g_font);
    y += 26;
    g_chk_taskbar = add_ctrl(L"BUTTON", L"", BS_AUTOCHECKBOX, 0, 20, y, 360, 22, hwnd, IDC_CHK_TASKBAR, g_font);
    y += 26;
    g_chk_start_min = add_ctrl(L"BUTTON", L"", BS_AUTOCHECKBOX, 0, 20, y, 360, 22, hwnd, IDC_CHK_START_MIN, g_font);
    y += 26;
    g_chk_wake_icons_click = add_ctrl(L"BUTTON", L"", BS_AUTOCHECKBOX, 0, 20, y, 360, 22, hwnd, IDC_CHK_WAKE_ICONS_CLICK, g_font);
    y += 26;
    g_chk_wake_taskbar_click = add_ctrl(L"BUTTON", L"", BS_AUTOCHECKBOX, 0, 20, y, 360, 22, hwnd, IDC_CHK_WAKE_TASKBAR_CLICK, g_font);
    y += 26;
    g_chk_windowed_apps = add_ctrl(L"BUTTON", L"", BS_AUTOCHECKBOX, 0, 20, y, 360, 22, hwnd, IDC_CHK_WINDOWED_APPS, g_font);

    y += 34;
    g_btn_autostart = add_ctrl(L"BUTTON", L"", BS_PUSHBUTTON, 0, 20, y, 360, 30, hwnd, IDC_BTN_AUTOSTART, g_font);

    y += 38;
    g_btn_restore = add_ctrl(L"BUTTON", L"", BS_PUSHBUTTON, 0, 20, y, 175, 30, hwnd, IDC_BTN_RESTORE, g_font);
    g_btn_exit = add_ctrl(L"BUTTON", L"", BS_PUSHBUTTON, 0, 205, y, 175, 30, hwnd, IDC_BTN_EXIT, g_font);

    y += 38;
    g_lbl_status = add_ctrl(L"STATIC", L"", SS_LEFT, 0, 20, y, 360, 22, hwnd, IDC_STATUS_LABEL, g_font);

    populate_controls_from_cfg();
}

static LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wp;
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(24, 28, 36));
            return (LRESULT)g_bg_brush;
        }
        case WM_COMMAND: {
            int id = LOWORD(wp);
            int code = HIWORD(wp);
            switch (id) {
                case IDC_COMBO_LANG:
                    if (code == CBN_SELCHANGE) {
                        auto_save(0);
                        apply_language();
                    }
                    return 0;
                case IDC_CHK_ICONS:
                case IDC_CHK_TASKBAR:
                case IDC_CHK_START_MIN:
                case IDC_CHK_WAKE_ICONS_CLICK:
                case IDC_CHK_WAKE_TASKBAR_CLICK:
                case IDC_CHK_WINDOWED_APPS:
                    if (code == BN_CLICKED) {
                        auto_save(0);
                    }
                    return 0;
                case IDC_CURVE:
                    if (code == CBN_SELCHANGE) {
                        auto_save(0);
                    }
                    return 0;
                case IDC_IDLE_SEC:
                case IDC_FADE_OUT:
                case IDC_FADE_IN:
                case IDC_POLL_MS:
                    if (code == EN_CHANGE) {
                        auto_save(0);
                    } else if (code == EN_KILLFOCUS) {
                        auto_save(1);
                    }
                    return 0;
                case IDC_BTN_RESTORE:
                    g_event = CDF_EVENT_RESTORE;
                    set_status(cur_lang()->status_restored);
                    return 0;
                case IDC_BTN_AUTOSTART: {
                    int next = is_autostart_enabled() ? 0 : 1;
                    const LangStrings *L = cur_lang();
                    if (set_autostart_enabled(next)) {
                        update_autostart_button();
                        set_status(next ? L->status_autostart_on : L->status_autostart_off);
                    } else {
                        set_status(L->status_autostart_err);
                    }
                    return 0;
                }
                case IDC_BTN_EXIT:
                    g_event = CDF_EVENT_EXIT;
                    return 0;
                case IDM_OPEN:
                    show_settings_window();
                    return 0;
                case IDM_PAUSE:
                    g_paused = g_paused ? 0 : 1;
                    g_event = CDF_EVENT_PAUSE;
                    set_status(g_paused ? cur_lang()->status_paused : cur_lang()->status_resumed);
                    return 0;
                case IDM_AUTOSTART: {
                    int next = is_autostart_enabled() ? 0 : 1;
                    set_autostart_enabled(next);
                    update_autostart_button();
                    return 0;
                }
                case IDM_RESTORE:
                    g_event = CDF_EVENT_RESTORE;
                    return 0;
                case IDM_EXIT:
                    g_event = CDF_EVENT_EXIT;
                    return 0;
            }
            break;
        }
        case WM_CDF_TRAY:
            if (lp == WM_LBUTTONUP || lp == WM_LBUTTONDBLCLK) {
                show_settings_window();
            } else if (lp == WM_RBUTTONUP || lp == WM_CONTEXTMENU) {
                show_tray_menu(hwnd);
            }
            return 0;
        case WM_SYSCOMMAND:
            if ((wp & 0xFFF0) == SC_MINIMIZE) {
                hide_to_tray();
                return 0;
            }
            break;
        case WM_CLOSE:
            hide_to_tray();
            return 0;
        case WM_QUERYENDSESSION:
            return TRUE;
        case WM_ENDSESSION:
            if (wp) {
                cdf_restore_all_safe();
                g_event = CDF_EVENT_EXIT;
            }
            return 0;
        case WM_DESTROY:
            cdf_restore_all_safe();
            if (g_tray_added) {
                Shell_NotifyIconW(NIM_DELETE, &g_nid);
                g_tray_added = 0;
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static int has_minimized_arg(void) {
    const wchar_t *cmd = GetCommandLineW();
    if (!cmd) return 0;
    return wcsstr(cmd, L"--minimized") != NULL || wcsstr(cmd, L"-minimized") != NULL;
}

int cdf_ui_init(const CdfUiConfig *initial, int force_minimized) {
    g_single_mutex = CreateMutexW(NULL, TRUE, L"Local\\CleanDesktopFadeEco_SingleInstance");
    if (g_single_mutex && GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND existing = FindWindowW(WND_CLASS, NULL);
        if (existing) {
            ShowWindow(existing, SW_SHOW);
            ShowWindow(existing, SW_RESTORE);
            SetForegroundWindow(existing);
        }
        CloseHandle(g_single_mutex);
        g_single_mutex = NULL;
        return 0;
    }

    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);

    if (initial) {
        g_cfg = *initial;
    }

    g_bg_brush = CreateSolidBrush(RGB(246, 248, 250));
    g_icon = create_app_icon();

    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = wnd_proc;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hIcon = g_icon;
    wc.hIconSm = g_icon;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = g_bg_brush;
    wc.lpszClassName = WND_CLASS;
    RegisterClassExW(&wc);

    RECT wr = {0, 0, 404, 548};
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&wr, style, FALSE);
    int w = wr.right - wr.left;
    int h = wr.bottom - wr.top;
    int sx = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
    int sy = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;

    g_hwnd = CreateWindowExW(0, WND_CLASS, cur_lang()->wnd_title,
                             style, sx, sy, w, h, NULL, NULL, GetModuleHandleW(NULL), NULL);
    if (!g_hwnd) return 0;

    ZeroMemory(&g_nid, sizeof(g_nid));
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = g_hwnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    g_nid.uCallbackMessage = WM_CDF_TRAY;
    g_nid.hIcon = g_icon;
    wcscpy_s(g_nid.szTip, sizeof(g_nid.szTip) / sizeof(g_nid.szTip[0]), cur_lang()->tray_tip);
    if (Shell_NotifyIconW(NIM_ADD, &g_nid)) {
        g_tray_added = 1;
    }

    int start_min = force_minimized || g_cfg.start_minimized || has_minimized_arg();
    if (!start_min) {
        ensure_controls_built();
        ShowWindow(g_hwnd, SW_SHOW);
        UpdateWindow(g_hwnd);
    } else {
        /* Lazy UI: skip building child controls & CommonControls until user opens Settings. */
        ShowWindow(g_hwnd, SW_HIDE);
        cdf_trim_memory();
    }
    return 1;
}

void cdf_ui_wait_ms(unsigned int ms) {
    MsgWaitForMultipleObjects(0, NULL, FALSE, ms, QS_ALLINPUT);
    MSG msg;
    while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (g_hwnd && IsDialogMessageW(g_hwnd, &msg)) {
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

int cdf_ui_take_event(void) {
    int ev = g_event;
    g_event = CDF_EVENT_NONE;
    return ev;
}

void cdf_ui_get_config(CdfUiConfig *out) {
    if (out) *out = g_cfg;
}

int cdf_ui_is_paused(void) {
    return g_paused;
}

void cdf_ui_shutdown(void) {
    cdf_restore_all_safe();
    if (g_tray_added) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        g_tray_added = 0;
    }
    if (g_hwnd) {
        DestroyWindow(g_hwnd);
        g_hwnd = NULL;
    }
    if (g_font) { DeleteObject(g_font); g_font = NULL; }
    if (g_font_bold) { DeleteObject(g_font_bold); g_font_bold = NULL; }
    if (g_bg_brush) { DeleteObject(g_bg_brush); g_bg_brush = NULL; }
    if (g_icon) { DestroyIcon(g_icon); g_icon = NULL; }
    if (g_single_mutex) { CloseHandle(g_single_mutex); g_single_mutex = NULL; }
}
