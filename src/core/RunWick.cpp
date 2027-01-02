#include "RunWick.hpp"
#include <format>
#include <stdexcept>
#include <SDL3_mixer/SDL_mixer.h>

// Private Functions

// Track Callback
void trackCallback(void *userdata, MIX_Track *track) {
    MIX_PlayTrack(track, 0) ;
}

// Initialization
bool RunWick::initWindow() {
    if (bInitFailed) return false ;
    if (wnd) SDL_DestroyWindow(wnd) ;
    wnd = SDL_CreateWindow(sWindow.name.c_str(), sWindow.nWidth, sWindow.nHeight, 0) ;
    if (!wnd) {
        logError("create window") ;
        return false ;
    }
    
    if (rnd) SDL_DestroyRenderer(rnd) ;
    rnd = SDL_CreateRenderer(wnd, nullptr) ;
    if (!rnd) {
        logError("create renderer") ;
        return false ;
    }
    
    SDL_SetDefaultTextureScaleMode(rnd, SDL_SCALEMODE_PIXELART) ;
    
    // Load Icon
    surface = SDL_LoadSurface("./data/logo/cpp_logo.png") ;
    if (surface) {
        SDL_SetWindowIcon(wnd, surface) ;
        
        // Cleanup
        SDL_DestroySurface(surface) ;
        surface = nullptr ;
    } else {
        logError("load icon") ;
        // Won't return false
    }
    
    
    return true ;
}

// Player Variables Initialization
bool RunWick::initPlayer() {
    if (bInitFailed) {
        SDL_Log("Initialization Failed in previous functions, can't call %s\n", __FUNCTION__) ;
        return false ;
    }
    
    // Checking if renderer is exist or not
    if (!rnd) {
        SDL_Log("Renderer is not initialized - [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    player = new (std::nothrow) RW::Player ;
    if (!player) {
        SDL_Log("Failed to reserve memory for player! [%s]\n", __FUNCTION__) ;
        return false ;
    }
    player->setRenderer(rnd) ;
    
    
    // Loading Textures
    player->setIdleTexLocation("./data/character/knight/idle/idle.png")
        .setRunTexLocation("./data/character/knight/run/run.png")
        .setJumpTexLocation("./data/character/knight/jump/jump.png")
        .setJumpFallTexLocation("./data/character/knight/jump/jump_fall.png") ;
    // Checking for errors
    if (!player->initTextures()) {
        return false ;
    }
    
    if (!bNoAudio) {
        player->setAudioJumpLocation("./data/audio/effects/jump/jump1.ogg")
            .setAudioWalkLocation("./data/audio/effects/walk/footstep_carpet_000.ogg")
            .setMixerAudio(mixer) ;
        if (!player->initAudio()) {
            player->setPlayAudio(false) ;
        }
        player->setAudioVolume(0.1f) ;
    }
    return true ;
}

// Enemy Initialization
bool RunWick::initEnemy() {
    if (bInitFailed) {
        SDL_Log("Initialization Failed in previous functions, can't call %s\n", __FUNCTION__) ;
        return false ;
    }
    
    if (!rnd) {
        SDL_Log("Renderer is not initialized - [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    enemy = new (std::nothrow) RW::Enemy ;
    if (!enemy) {
        SDL_Log("Failed to reserve memory for enemy! [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    enemy->setRenderer(rnd) ;
    
    enemy->setEnemyGroundTexLocation("./data/character/enemy/goblin/Run.png")
        .setEnemySkyTexLocation("./data/character/enemy/flying_eye/fly.png") ;
    
    std::random_device rd ;
    std::uniform_real_distribution<float> spawn(0.86f, 2.75f) ;
    std::uniform_real_distribution<float> speed(310.f, 630.f) ; 
    
    enemy->setReserveArraySize(5) ;
    if (!enemy->init(rd, spawn, speed)) {
        return false ;
    }
    return true ;
}

// Background Variables Initialization
bool RunWick::initBackground() {
    if (bInitFailed) {
        SDL_Log("Initialization Failed in previous functions, can't call %s\n", __FUNCTION__) ;
        return false ;
    }
    
    // Checking if renderer is exist or not
    if (!rnd) {
        SDL_Log("Renderer is not initialized - [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    bg = new (std::nothrow) RW::Background ;
    if (!bg) {
        SDL_Log("Failed to reserve memory for background! [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    bg->setRenderer(rnd) ;
    
    bg->setGroundTexLocation("./data/background/ground.png")
        .setSkyTexLocation("./data/background/sky.png") ;
    
    if (!bg->initTextures()) {
        return false ;
    }
    
    return true ;
}

// Font Initialization
bool RunWick::initFont() {
    // Todo: Add font load, check for errors and write "Press "Enter" Enter to Start" and diable the text
    
    font = TTF_OpenFont("./data/fonts/KaushanScript-Regular.otf", FONT_SIZE) ;
    if (!font) {
        logError("Load Font") ;
        return false ;
    }
    
    surface = TTF_RenderText_Blended(font, startMessage.c_str(), startMessage.length(), WHITE) ;
    if (!surface) {
        logError("load font texture") ;
        return false ;
    }
    
    
    startMsgTex = SDL_CreateTextureFromSurface(rnd, surface) ;
    // Cleanup
    SDL_DestroySurface(surface) ;
    surface = nullptr ;
    
    surface = TTF_RenderText_Blended(font, gameOverMessage.c_str(), gameOverMessage.length(), WHITE) ;
    if (!surface) {
        logError("Load font texture") ;
        return false ;
    }
    
    overMsgTex = SDL_CreateTextureFromSurface(rnd, surface) ;
    // Cleanup
    SDL_DestroySurface(surface) ;
    surface = nullptr ;
    
    // Center Alignment
    float text_w, text_h ;
    SDL_GetTextureSize(startMsgTex, &text_w, &text_h) ;
    int wnd_w, wnd_h ;
    SDL_GetWindowSize(wnd, &wnd_w, &wnd_h) ;
    
    startMsgRect = {(wnd_w - text_w) / 2.f, (wnd_h - text_h) / 2.f, text_w, text_h} ;
    
    // Center Alignment
    SDL_GetTextureSize(startMsgTex, &text_w, &text_h) ;
    
    overMsgRect = {(wnd_w - text_w) / 2.f, ((wnd_h - text_h) / 2.f) - 45.f, text_w, text_h} ;
    return true ;
}
// Audio Initialization
bool RunWick::initAudio() {
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr) ;
    if (!mixer) {
        SDL_Log("Failed to load Mixer [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    audio_mainTheme = MIX_LoadAudio(mixer, "./data/audio/music/Pineapple Under The Sea.ogg", false) ;
    if (!audio_mainTheme) {
        SDL_Log("Failed to load audio [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    track = MIX_CreateTrack(mixer) ;
    if (!track) {
        SDL_Log("Failed to load track [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    if (!MIX_SetTrackAudio(track, audio_mainTheme)) {
        SDL_Log("Failed to set audio to track [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Setting Callback for main theme music
    if (!MIX_SetTrackStoppedCallback(track, trackCallback, NULL)) {
        SDL_Log("Failed to set callback function [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    MIX_SetTrackGain(track, fVolume) ;
    
    return true ;
}

// User Interface Initialization
bool RunWick::initUI() {
    ui = new (std::nothrow) RW::UI ;
    if (!ui) {
        SDL_Log("Failed to reserve memory for UI! [%s]\n", __FUNCTION__)  ;
        return false ;
    }
    
    int winW, winH ;
    SDL_GetWindowSize(wnd, &winW, &winH) ;
    ui->setRenderer(rnd)
        .setEventHandler(&evn)
        .openFont("./data/fonts/Arimo-Regular.ttf")
        .setFontSize(20)
        .setWindowSize(winW, winH)
        .setVisibility(true)
        .setTextStartString("Start")
        .setTextSettingsString("Settings")
        .setTextCreditsString("Credits")
        .setTextExitString("Exit")
        .setButtonBaseTextureLocation("data/UI/buttonLong_beige.png")
        .setButtonHoverTextureLocation("data/UI/buttonLong_beige.png")
        .setButtonPressedTextureLocation("data/UI/buttonLong_beige.png")
        .setBgTextureLocation("data/UI/SettingsUI.png")
        .setBackgroundAudio(&fVolume)
        .SetBackgroundTrack(track)
        .setSFXAudio(player->getAudioVolume())
        .setSFXTrack(player->getAudioTrack()) ;
    if (!ui->init()) {
        ui->setVisibility(false) ;
    }
    return true ;
}

// Events
void RunWick::updateEvent(float dt) {
    // Event Loop
    while (SDL_PollEvent(&evn)) {
        switch(evn.type) {
            // Exit Event
            case SDL_EVENT_QUIT: {
                bRunning = false ;
                break ;
            }
            
            // Key Events
            case SDL_EVENT_KEY_DOWN: {
                switch(evn.key.scancode) {
                    case SDL_SCANCODE_ESCAPE: {
                        if (!bRenderSimpleMessage) {
                            ui->setVisibility(!ui->getVisibility()) ;
                            ui->setCurrentUI(RW::MenuUI::MAIN) ;
                        }
                        break ;
                    }
                    
                    // Enter key
                    case SDL_SCANCODE_RETURN: {
                        if (!bStart) {
                            ui->setVisibility(false) ;
                            player->start() ;
                            bStart = true ;
                            bShowStartMsg = false ;
                            bShowOverMsg = false ;
                        }
                        
                        break ;
                    }
                    
                    default: break ;
                }
                break ;
            }
            
            default: break ;
        }
        
        ui->update() ;
        if (ui->getVisibility()) {
            if (ui->startRequested()) {
                ui->resetAllRequest() ;
                ui->setVisibility(false) ;
                if (!bStart) {
                    player->start() ;
                    bStart = true ;
                    bShowStartMsg = false ;
                    bShowOverMsg = false ;
                }
            } else if (ui->settingsRequested()) {
                ui->resetAllRequest() ;
                ui->setCurrentUI(RW::MenuUI::SETTINGS) ;
            } else if (ui->creditsRequested()) {
                ui->resetAllRequest() ;
                ui->setCurrentUI(RW::MenuUI::CREDITS) ;
            } else if (ui->exitRequested()) {
                ui->resetAllRequest() ;
                bRunning = false ;
            }
        }
    }
    
    
    

    
    now = SDL_GetTicksNS() ;
    dt = (now - last) / 1'000'000'000.f ;
    if (dt >= 0.25f) [[unlikely]] { dt = 0.25 ; }
    
    if (!ui->getVisibility()) [[likely]] {
        player->update(dt) ;
        if (bStart) [[likely]] {
            bg->update(dt) ;
            enemy->update(dt, player->getPlayerLocation()) ;
        }
    }
    
    if (enemy->isCollided()) [[unlikely]] {
        enemy->cleanAll() ;
        player->setPlayerStatus(false) ;
        player->reset() ;
        bStart = false ;
        bShowOverMsg = true ;
        bShowStartMsg = true ;
    }
    
    
}

// Render Update
void RunWick::updateRender() {
    SDL_RenderClear(rnd) ;
    
    bg->render() ;
    player->render() ;
    enemy->render() ;
    ui->render() ;
    
    
    if (!ui->getVisibility()) [[unlikely]] {
        if (bShowStartMsg) [[unlikely]] {
            SDL_RenderTexture(rnd, startMsgTex, nullptr, &startMsgRect) ;
        }
        
        if (bShowOverMsg) [[unlikely]] {
            SDL_RenderTexture(rnd, overMsgTex, nullptr, &overMsgRect) ;
        }    
    }
    
    SDL_RenderPresent(rnd) ;
    if (sWindow.nDefaultFPS > 0) [[unlikely]] {
        SDL_Delay(1000 / sWindow.nDefaultFPS) ;
    }
}

void RunWick::msgShow(MsgStats state, const char *message, const char *title) {
    using enum MsgStats ;
    switch(state) {
        case INFO: {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, title, message, nullptr) ;
            break ;
        }
        
        case ERROR: [[likely]] {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, message, nullptr) ;
            break ;
        }
        
        default: {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Undefined Reference", "MessageStats Fallback to Default, Unrecognized Enum Status", nullptr) ;
            break ;
        }
    }
}

void RunWick::logError(const char *cause, bool getSDLError) {
    SDL_Log("Failed to %s", std::format("{}: {}", cause, getSDLError ? SDL_GetError() : "").c_str()) ;
}

// Constructor
RunWick::RunWick(const WindowSettings windowSettings) : sWindow(windowSettings) {
}

// Destructor
RunWick::~RunWick() {
    if (player) {
        delete player ;
        player = nullptr ;
    }
    
    if (enemy) {
        delete enemy ;
        enemy = nullptr ;
    }
    
    if (bg) {
        delete bg ;
        bg = nullptr ;
    }
    
    if (ui) {
        delete ui ;
        ui = nullptr ;
    }
    
    
    if (track) {
        MIX_DestroyTrack(track) ;
        track = nullptr ;
    }
    
    if (audio_mainTheme) {
        MIX_DestroyAudio(audio_mainTheme) ;
        audio_mainTheme = nullptr ;
    }
    
    if (mixer) {
        MIX_DestroyMixer(mixer) ;
    }
    
    if (overMsgTex) {
        SDL_DestroyTexture(overMsgTex) ;
        overMsgTex = nullptr ;
    }
    
    if (startMsgTex) {
        SDL_DestroyTexture(startMsgTex) ;
        startMsgTex = nullptr ;
    }
    
    if (font) {
        TTF_CloseFont(font) ;
        font = nullptr ;
    }
    
    if (surface) {
        SDL_DestroySurface(surface) ;
        surface = nullptr ;
    }
    
    if (rnd) {
        SDL_DestroyRenderer(rnd) ;
    }
    
    if (wnd) {
        SDL_DestroyWindow(wnd) ;
        wnd = nullptr ;
    }
    
    MIX_Quit() ;
    TTF_Quit() ;
    SDL_Quit() ;
}


// Getter
float RunWick::getBackgroundVolume() const noexcept {
    return fVolume ;
}
    
// Setter

void RunWick::setBackgroundVolume(const float volume) noexcept {
    if (volume > 0) {
        SDL_Log("Can't assign negative volume [%s]\n", __FUNCTION__) ;
        return ;
    }
    
    fVolume = volume ;
}

void RunWick::setRenderColor(SDL_Color color) {
    if (!bInited || bInitFailed) {
        msgShow(MsgStats::ERROR, "Can't set the render color when uninitialized, call init() first/again", "UnInitialized") ;
        return ;
    }
    
    SDL_SetRenderDrawColor(rnd, color.r, color.g, color.b, color.a) ;
}
// Functions
void RunWick::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) { 
        msgShow(MsgStats::ERROR, std::format("Failed to initialize SDL3 VIDEO & AUDIO, Fallback to SW, SDL Error: {}", SDL_GetError()).c_str(), "Initialization Error") ; ;
        
        // Experimental, not SW tested (no gpu)
        SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software") ;
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            msgShow(MsgStats::ERROR, "Failed to Downgrade to SW", "Downgrade Failure") ;
            throw std::runtime_error("Downgrade SW Failure") ;
        }
    }
    
    // Initializing Audio
    if (!SDL_Init(SDL_INIT_AUDIO)) {
        SDL_Log("No detected Audio or sound driver, game runs without sounds [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bNoAudio = true ;
    }
    
    if (!bNoAudio && !MIX_Init()) {
        SDL_Log("Failed to initialize SDL3_Mixer [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
    }
    
    if (!TTF_Init()) {
        SDL_Log("Failed to Initialize TTF! [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bInitFailed = true ;
    }
    
    if (!initWindow()) {
        bInitFailed = true ;
    }
    
    if (!bNoAudio && !initAudio()) {
        bNoAudio = true ;
    }
    
    if (!initPlayer()) {
        bInitFailed = true ;
    }
    
    if (!initEnemy()) {
        bInitFailed = true ;
    }
    
    if (!initBackground()) {
        bInitFailed = true ;
    }
    
    if (!initFont()) {
        bInitFailed = true ;
    }
    
    if (!initUI()) {
        ui->setVisibility(false) ;
        bRenderSimpleMessage = true ;
    }
    
    
    bInited = true ;
    return ;
}

// Game Loop
void RunWick::run() {
    if (!bInited) {
        msgShow(MsgStats::ERROR, "Not initialized, call init() first", "UnInitialized") ;
        return ;
    }
    
    if (bInitFailed) {
        msgShow(MsgStats::ERROR, "Initialization failed, call init() again", "Init Failed") ;
        return ;
    }
    
    
    bg->setGroundSize(sWindow.nWidth, sWindow.nHeight) ;
    bg->setSkySize(sWindow.nWidth, sWindow.nHeight) ;
    if (!bNoAudio) {
        if (!MIX_PlayTrack(track, 0)) {
            SDL_Log("Something happened playing audio [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
            bNoAudio = true ;
        }
    }
    last = SDL_GetTicksNS() ;
    while(bRunning) [[likely]] {
        updateEvent(dt) ;
        last = now ;
        updateRender() ;
        
    }
}
