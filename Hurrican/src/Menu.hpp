// Datei : Menu.hpp

// --------------------------------------------------------------------------------------
//
// Menu-Klasse für das
// Hurrican Hauptmenu
//
// (c) 2002 Jörg M. Winterstein
//
// --------------------------------------------------------------------------------------

#ifndef _MENU_HPP_
#define _MENU_HPP_

// --------------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------------

#include <vector>
#include "DX8Sprite.hpp"
#include "Globals.hpp"

// --------------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------------

constexpr int MAX_STARS = 300;                   // Anzahl scrollender Sterne im Hintergrund
constexpr int MAX_HIGHSCORES = 10;               // Anzahl der Highscore-Einträge
constexpr int MAX_SAVEGAMES = 10;                // Anzahl der Savegame Slots
constexpr int MAX_COLORS = 99 + MAX_HIGHSCORES;  // Anzahl der Blink-Farben in der Highscore

// ----- Defines für die Menu-Zustände

enum {
  MENUZUSTAND_MAINMENU = 0,
  MENUZUSTAND_STARTGAME = 1,
  MENUZUSTAND_VOLUMES = 2,
  MENUZUSTAND_TUTORIAL = 6,
  MENUZUSTAND_PLAYERCOUNT = 7,
  MENUZUSTAND_SELECTSKILL = 8,
  MENUZUSTAND_LOADGAME = 9,
  MENUZUSTAND_SAVEGAME = 10,
  MENUZUSTAND_ENTERNAME = 11,
  MENUZUSTAND_LANGUAGE = 12,
  MENUZUSTAND_TASTEN = 13,
  MENUZUSTAND_BUTTONS = 14,
  MENUZUSTAND_DISPLAY = 15,
  MENUZUSTAND_SOUND_OPTIONS
};

// ----- Defines für die einzelnen Menu-Punkte

enum {
  MENUPUNKT_STARTGAME = 0,
  MENUPUNKT_CONTINUEGAME = 1,
  MENUPUNKT_VOLUMES = 2,
  MENUPUNKT_HIGHSCORES = 3,
  MENUPUNKT_CREDITS = 4,
  MENUPUNKT_END = 5
};

// DKS - Added missing defines (In the correct order!) for VOLUMES sub-menu, a.k.a. PREFERENCES sub-menu

enum {
  MENUPUNKT_VOLUMES_SOUND,
  MENUPUNKT_VOLUMES_TASTEN,
  MENUPUNKT_VOLUMES_LANGUAGE,
  MENUPUNKT_VOLUMES_DETAILS,
  MENUPUNKT_VOLUMES_DISPLAY
};

enum {
  SOUND_EFFECTS_ROW, SOUND_MUSIC_ROW, SOUND_MENU_ROW, SOUND_ROW_COUNT
};

enum {
  DISPLAY_MODE = 0,
  DISPLAY_ASPECT,
  DISPLAY_SPLITSCREEN_TYPE,
  DISPLAY_RESOLUTION,
  DISPLAY_VSYNC,
  DISPLAY_TEXTURE_FILTERING,
  DISPLAY_CRT_FILTER,
  DISPLAY_BRIGHTNESS,
  DISPLAY_APPLY,
  DISPLAY_LAST = DISPLAY_APPLY
};

// DKS - Controls-reconfiguration menu: (Menu "tasten")

enum {
  MENU_TASTEN_DEFAULTS_LINE = 0,
  MENU_TASTEN_PLAYER_LINE = 1,
  MENU_TASTEN_TYPE_LINE = 2,
  MENU_TASTEN_RUMBLE_LINE = 3,
  MENU_TASTEN_SENSITIVITY_LINE,
  MENU_TASTEN_NUM_NON_CONTROLS,  // Number of non-controls lines (before assignable controls begin)
  MENU_TASTEN_NUM_CONTROLS = MAX_AKTIONEN - RetiredWeaponSlots,     // Number of assignable-controls lines
  MENU_TASTEN_NUM_LINES = (MENU_TASTEN_NUM_CONTROLS + MENU_TASTEN_NUM_NON_CONTROLS)
};

// --------------------------------------------------------------------------------------
// Strukturen
// --------------------------------------------------------------------------------------

// --------------------------------------------------------------------------------------
// Struktur eines Sternes im Hintergrund
// --------------------------------------------------------------------------------------

struct StarStruct {
    float Count;    // Zähler von 0 bis 2 PI
    float Abstand;  // Abstand zur Mitte
    int Ebene;      // Ebene (Helligkeit) = Drehgeschwindigkeit
};

// --------------------------------------------------------------------------------------
// Struktur zum Speichern eines Highscore Eintrages
// --------------------------------------------------------------------------------------

// DKS - Changed size of Name[] char array from 30 to 32 here, to reflect actual padding
//      that always occurred inside the struct. Also changed data types to explicitly
//      match their original binary representation to make loading/saving files robust.
struct HighscoreStruct {
    char Name[32];  // Name
    int32_t Score;  // Punkte
    int32_t Stage;  // Level
    int32_t Skill;  // Schwierigkeitsgrad
    int32_t Pruefsumme;
};

static_assert(sizeof(HighscoreStruct) == 48, "Size of HighscoreStruct is wrong");

// --------------------------------------------------------------------------------------
// Struktur zum Speichern und laden eines Savegames
// --------------------------------------------------------------------------------------

// DKS - Made data types explicitly represent their binary size
//      to make loading/saving files more robust:
struct SavegameStruct {
    char Name[40];                     // Name des Savegames
    float Energy[2];                   // Energie
    float Armour[2];                   // Rad Energie
    float Shield[2];                   // Noch Schild ?
    float AutoFire[2];                 // Noch Dauerfeuer?
    float RiesenShot[2];               // Noch Fettboller?
    int32_t Players;                   // Playercount
    int32_t Score;                     // Punkte des Spielers
    int32_t Stage;                     // Aktuelles Level
    int32_t Skill;                     // 0 = easy, 1 = medium, 2 = hard
    int32_t NewStage;                  // Neues Level
    int32_t CollectedDiamonds;         // Anzahl gesammelter Edelsteine
    int32_t Lives[2];                  // Wieviele Leben noch ?
    int32_t SelectedWeapon[2];         // gewählte Waffe
    int32_t CurrentWeaponLevel[2][4];  // Aktuelles Level       der Waffen 1-4
    int32_t CollectedPowerUps[2][4];   // Gesammelt Powerups    der Waffen 1-4
    int32_t NextWeaponLevel[2][4];     // Nächste   Waffenstufe der Waffen 1-4
    int32_t BlitzLength[2];            // Länge des Blitzes
    int32_t PowerLines;                // Anzahl an Powerlines
    int32_t Grenades;                  // Anzahl an Granaten
    int32_t SmartBombs;                // Anzahl an SmartBomben (Druckwellen)
    int32_t Pruefsumme;                // Prüfsumme für die Savegames
};

static_assert(sizeof(SavegameStruct) == 240, "Size of SavegameStruct is wrong");

// --------------------------------------------------------------------------------------
// Menu-Klasse
// --------------------------------------------------------------------------------------

class MenuClass {
  private:
    int Sprachgrafik;                      // Welche Menugrafik verwenden ?
    float xpos, ypos;                      // Position  des Menus
    float ScrollPos;                       // Scrollposition des Hintergrundes
    int BlinkOffset;                       // Offset des Highscore Blinkens
    float BlinkCounter;                    // Offset des Blinkcounters
    int CreditsOffset;                     // Offset der Credits im StringArray
    float CreditsPosition;                 // Offset der Credits am Screen
    bool creditsFastForward = false;
    bool AuswahlPossible = false;                  // Auswahl möglich ?
    float ShowLanguageInfoCounter;         // Wie lange wird das Fenster mit Infos zum Language-File angezeigt ?
    float LoadingProgress;
    float LoadingItemsToLoad;
    int LoadingItemsLoaded;
    Uint32 LastLoadingFrame = 0;
    DisplaySettings pendingDisplay;
    const char *displayStatus = nullptr;
    Uint32 displayStatusStarted = 0;
    bool showVsyncWarning = false;
    int volumeAdjustmentDirection = 0;
    Uint32 volumeAdjustmentTime = 0;
    int lastMenuJoystick = -1;
    const DirectJoystickClass *remapJoystick = nullptr;
#if SDL_VERSION_ATLEAST(2, 0, 0)
    SDL_JoystickID remapInstance = -1;
#endif

    StarStruct Stars[MAX_STARS];              // Hintergrund-Sterne
    SavegameStruct Savegames[MAX_SAVEGAMES];  // Die Savegames (für Load Game)

    DirectGraphicsSprite MenuStar;   // Stern im Hintergrund
    DirectGraphicsSprite MenuTitel;  // Hurrican Schriftzug
    DirectGraphicsSprite MenuNebel;  // Nebel-Hintergrund des Menus
    DirectGraphicsSprite MenuGfx;    // Grafiken für das Menu
    DirectGraphicsSprite MenuKasten[2];
    DirectGraphicsSprite Skills;

  public:
    // DKS - These are now members here instead of being globals in Main.cpp:
    DirectGraphicsSprite LoadingScreen;  // Splash Screen im Fullscreen
    DirectGraphicsSprite LoadingBar;     // Fortschrittsbalken

    std::vector<HighscoreStruct> Highscores;
    size_t firstScoreRow = 0;

    int AktuellerPunkt;    // Aktuell gewählter Menupunkt
    int AktuellerZustand;  // Aktueller Menu-Unterpunkt
    int CurrentPlayer = 0;
    int pendingDirection = -1;
    const char *bindingNotice = nullptr;

    int NewScore;                        // Neue Punktezahl
    int NewStage;                        // Neue Stage
    int NewSkill;                        // Neuer Skill
    std::string NewName;
    char nameLetter = 0;
    int lastNameKey = -1;
    bool control_reassignment_occuring;  // Für Tasten / Button Konfiguration

    float Rotation;   // Rotationsgrad
    int RotationDir;  // Rotationsrichtung

    MenuClass();   // Menu initialisieren und Grafiken laden
    ~MenuClass() = default;  // Menu freigeben

    void ShowMenuBack();            // Hintergrund des Menus
    void ShowMenu();                // Menu anzeigen
    int PendingBrightnessGain() const { return pendingDisplay.BrightnessGain(); }
    void DoMenu();                  // Alles machen, was da Menu betrifft =)
    void LoadSavegames();           // Savegame Structs mit Daten füllen
    void ShowSavegames(int Highlight);  // Verfügbare Savegames anzeigen
    void LoadHighscore();           // Highscoreliste laden
    void SubmitScore(const std::string &name);
    void SaveHighscore();           // Highscoreliste speichern
    void ResetHighscore();          // Highscoreliste resetten
    void ShowLanguageInfo();        // Infos aus der Language file anzeigen
    void CheckForNewHighscore();
    void ResetProgressBar();
    void StartProgressBar(int items);
    bool UpdateLoadingProgress(bool finished);
    void DrawProgressBar();

#ifndef NDEBUG
    int ItemsLoaded() const { return LoadingItemsLoaded; }
#endif
};

// --------------------------------------------------------------------------------------
// Externals
// --------------------------------------------------------------------------------------

extern MenuClass *pMenu;
extern const char *Credits[];
extern int CreditsCount;
// DKS - Made a version of the above credits text array meant for use on
//      low resolution displays that use text scaling. Long lines are split,
//      and there's less repeated blank lines.
extern const char *LowResCredits[];
extern int LowResCreditsCount;

#endif
