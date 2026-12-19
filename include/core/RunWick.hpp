#ifndef RUNWICK_HPP
#define RUNWICK_HPP

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_mixer/SDL_mixer.h>


#include "GameTexture.hpp"
#include "Settings.hpp"
#include "GameUI.hpp"

class RunWick {
private:
    // Private Variables
    
    // Booleans
    bool bInited = false ;
    bool bInitFailed = false ;
    bool bRunning = true ;
    bool bStart = false ;
    bool bShowStartMsg = true ;
    bool bShowOverMsg = false ;
    bool bNoAudio = false ; 
    bool bRenderSimpleMessage = false ;
    
    // MessageBox Settings
    enum class MsgStats {
        INFO, ERROR
    }; 
    
    // Window Settings Structure, for holding initial variables building a window
    WindowSettings sWindow ;
    
    // SDL3 Variables
    SDL_Window *wnd = nullptr ;
    SDL_Renderer *rnd = nullptr ;
    
    // SDL3 Mixer Variables
    MIX_Mixer *mixer = nullptr ;
    MIX_Track *track = nullptr ;
    MIX_Audio *audio_mainTheme = nullptr ;
    float fVolume = 0.5f ;
    
    // Fonts
    TTF_Font *font = nullptr ;
    const int FONT_SIZE = 40 ;
    const SDL_Color WHITE {255, 255, 255, 200} ;
    SDL_FRect startMsgRect ;
    SDL_FRect overMsgRect ;
    
    // Messages
    std::string startMessage = "Press [Enter] to start" ;
    std::string gameOverMessage = "Game Over" ;
    
    // Images & Textures
    SDL_Surface *surface = nullptr ;
    SDL_Texture *startMsgTex = nullptr ;
    SDL_Texture *overMsgTex = nullptr ;
    
    // Player & Background Class
    RW::Player *player = nullptr ;
    RW::Enemy *enemy = nullptr ;
    RW::Background *bg = nullptr ;
    
    // UI Class
    RW::UI *ui = nullptr ;
    
    // Event Handler
    SDL_Event evn ;
    
    // Timer & dt
    Uint64 last, now;
    float dt ;
    
    // Private Functions
    bool initWindow() ; // Initialization
    bool initAudio() ; // Audio Initialization
    bool initPlayer() ; // Player Variables Initialization
    bool initEnemy() ; // Enemy Initialization
    bool initBackground() ; // Background Variables Initialization
    bool initFont() ; // Font Initialization
    bool initUI() ; // User Interface Initialization
    void updateEvent(float dt) ; // Events
    void updateRender() ;
    
    
    // Loggers
    void msgShow(MsgStats state, const char *message, const char *title) ;
    void logError(const char *cause, bool getSDLError = true) ;
public:
    // Constructor
    RunWick(WindowSettings windowSettings = {}) ;
    // Destructor
    ~RunWick() ;
    
    // Getter
    float getBackgroundVolume() const noexcept ;
    // Setter
    void setBackgroundVolume(const float volume) noexcept ;
    void setRenderColor(SDL_Color color) ;
    // Functions
    void init() ;
    void run() ;
};

#endif // RUNWICK_HPP
