#include "GameUI.hpp"

using namespace RW ;

// Private functions
bool UI::loadTexts() {
    if (!font) {
        SDL_Log("Font is null. Attempt to Open font\n") ;
        font = TTF_OpenFont("data/fonts/KaushanScript-Regular.otf", nFontSize) ;
        if (!font) {
            SDL_Log("Failed to open font [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
            return false ;
        }
        bFontOpened = true ;
    }
    
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    // Load Texts
    
    // Start Text
    surf = TTF_RenderText_Blended(font, sTextStart.c_str(), sTextStart.length(), textColor) ;
    if (!surf) {
        SDL_Log("Failed to create start text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    textStartRect.w = surf->w ;
    textStartRect.h = surf->h ;
    
    // Load Texts to Texture
    textStart = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!textStart) {
        SDL_Log("Failed to Load text Start [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    
    // Settings Text
    surf = TTF_RenderText_Blended(font, sTextSettings.c_str(), sTextSettings.length(), textColor) ;
    if (!surf) {
        SDL_Log("Failed to create Settings text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    
    textSettingsRect.w = surf->w ;
    textSettingsRect.h = surf->h ;
    
    // Load Texts to Texture
    textSettings = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!textSettings) {
        SDL_Log("Failed to Load text Settings [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    
    // Credits Text
    surf = TTF_RenderText_Blended(font, sTextCredits.c_str(), sTextCredits.length(), textColor) ;
    if (!surf) {
        SDL_Log("Failed to create Credits text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    
    textCreditsRect.w = surf->w ;
    textCreditsRect.h = surf->h ;
    
    // Load Texts to Texture
    textCredits = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!textCredits) {
        SDL_Log("Failed to Load text Credits [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    
    // Exit Text
    surf = TTF_RenderText_Blended(font, sTextExit.c_str(), sTextExit.length(), textColor) ;
    if (!surf) {
        SDL_Log("Failed to create Exit text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    
    textExitRect.w = surf->w ;
    textExitRect.h = surf->h ;
    
    // Load Texts to Texture
    textExit = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!textExit) {
        SDL_Log("Failed to Load text Exit [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    
    TTF_SetFontSize(font, nFontSize + 25) ;
    // MainUI Text
    surf = TTF_RenderText_Blended(font, sTextMainUI.c_str(), sTextMainUI.length(), textColor) ;
    if (!surf) {
        SDL_Log("Failed to create Exit text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    TTF_SetFontSize(font, nFontSize) ;
    
    textMainUIRect.w = surf->w ;
    textMainUIRect.h = surf->h ;
    
    // Load Texts to Texture
    textMainUITexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!surf) {
        SDL_Log("Failed to create MainUI text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    
    return true ;
}

bool UI::loadTextures() {
    btnBaseTexture = IMG_LoadTexture(rnd, btnBaseTextureLocation.c_str()) ;
    if (!btnBaseTexture) {
        SDL_Log("Failed to load Base Button Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    btnHoverTexture = IMG_LoadTexture(rnd, btnBaseTextureLocation.c_str()) ;
    if (!btnHoverTexture) {
        SDL_Log("Failed to load Hover Button Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    btnPressedTexture = IMG_LoadTexture(rnd, btnPressedTextureLocation.c_str()) ;
    if (!btnPressedTexture) {
        SDL_Log("Failed to load Pressed Button Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    btnStartTexture = btnBaseTexture ;
    btnSettingsTexture = btnBaseTexture ;
    btnCreditsTexture = btnBaseTexture ;
    btnExitTexture = btnBaseTexture ;
    
    SDL_SetTextureColorMod(btnHoverTexture, btnHoverColor.r, btnHoverColor.g, btnHoverColor.b) ;
    SDL_SetTextureColorMod(btnPressedTexture, btnPressColor.r, btnPressColor.g, btnPressColor.b) ;
    
    // Background Texture
    bgTexture = IMG_LoadTexture(rnd, bgTextureLocation.c_str()) ;
    if (!bgTexture) {
        SDL_Log("Failed to load background Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    return true ;
}

void UI::initSize() {
    // Background Alignment
    bgMainUIRect.w = 300 ;
    bgMainUIRect.h = 580 ;
    
    bgMainUIRect.x = (wWidth - bgMainUIRect.w) / 2.f ;
    bgMainUIRect.y = (wHeight - bgMainUIRect.h) / 2.f ;
    
    // Button Center Alignment
    btnStartRect.w = btnCreditsRect.w = btnExitRect.w = btnSettingsRect.w = btnWidth ;
    btnStartRect.h = btnCreditsRect.h = btnExitRect.h = btnSettingsRect.h = btnHeight ;
    
    btnStartRect.x = (wWidth - btnStartRect.w) / 2.f ;
    btnStartRect.y = ((wHeight - btnStartRect.h) / 2.f) - 150 ;
    
    btnSettingsRect.x = (wWidth - btnSettingsRect.w) / 2.f ;
    btnSettingsRect.y = ((wHeight - btnSettingsRect.h) / 2.f) - 50 ;
    
    btnCreditsRect.x = (wWidth - btnCreditsRect.w) / 2.f ;
    btnCreditsRect.y = ((wHeight - btnCreditsRect.h) / 2.f) + 50 ;
    
    btnExitRect.x = (wWidth - btnExitRect.w) / 2.f ;
    btnExitRect.y = ((wHeight - btnExitRect.h) / 2.f) + 150 ;
    
    // Text Center Alignment
    textStartRect.x = btnStartRect.x + (btnStartRect.w - textStartRect.w) / 2.f ;
    textStartRect.y = btnStartRect.y + (btnStartRect.h - textStartRect.h) / 2.f ;
    
    textSettingsRect.x = btnSettingsRect.x + (btnSettingsRect.w - textSettingsRect.w) / 2.f ;
    textSettingsRect.y = btnSettingsRect.y + (btnSettingsRect.h - textSettingsRect.h) / 2.f ;
    
    textCreditsRect.x = btnCreditsRect.x + (btnCreditsRect.w - textCreditsRect.w) / 2.f ;
    textCreditsRect.y = btnCreditsRect.y + (btnCreditsRect.h - textCreditsRect.h) / 2.f ;
    
    textExitRect.x = btnExitRect.x + (btnExitRect.w - textExitRect.w) / 2.f ;
    textExitRect.y = btnExitRect.y + (btnExitRect.h - textExitRect.h) / 2.f ;
    
    textMainUIRect.x = bgMainUIRect.x + (bgMainUIRect.w - textMainUIRect.w) / 2.f ;
    textMainUIRect.y = bgMainUIRect.y + 20 ;
    
}

bool UI::initSettingsUI() {
    sUI.setBgText("Background")
        .setSFXText("SFX")
        .setIncreaseText("+")
        .setDecreaseText("-")
        .setRenderer(rnd)
        .setEventHandler(evn)
        .setButtonBaseTexture(btnBaseTexture)
        .setButtonHoverTexture(btnHoverTexture)
        .setButtonPressedTexture(btnPressedTexture)
        .setButtonSize(30, 30)
        .setFont(font)
        .setWindowSize(wWidth, wHeight)
        .setUIBackgroundTexture(bgTexture)
        .setSFXAudio(fSFXVolume)
        .setSFXTrack(sfxTrack)
        .setBackgroundAudio(fBgVolume)
        .SetBackgroundTrack(bgTrack) ;
    if (!sUI.init()) {
        return false ;
    }
    return true ;
}

bool UI::initCreditsUI() {
    cUI.setbackgroundCreditsText("Background - by SalaxDev")
        .setcharacterEnemyCreditsText("Enemy characters - By LuizMelo")
        .setcharacterKnightCreditsText("Knight character - By aamatniekss")
        .setfontArimoCreditsText("Arimo Font - By GoogleFonts")
        .setfontKaushanCreditsText("Kaushan Font - By Igino Marini & Pablo Impallari")
        .setlogoCreditsText("cpp-logo - By Benio101")
        .setmusicCreditsText("Pineapple Under The Sea - By Cozy tunes")
        .setprojectCreditsText("RunWick - Made By SalaxDev")
        .setsfxCreditsText("SFX - By Kenney")
        .setUICreditsText("Background UI - By Humble Pixel")
        .setBaseTexture(btnBaseTexture)
        .setHoverTexture(btnHoverTexture)
        .setPressTexture(btnPressedTexture)
        .setBgTexture(bgTexture)
        .setBgSize(950, 550) 
        .setRenderer(rnd)
        .setEventHandler(evn)
        .setFont(font)
        .setWindowSize({0, 0, (float) wWidth, (float) wHeight}) ;
    if (!cUI.init()) {
        return false ;
    }
    return true ;
}

bool UI::mouseOnRect(SDL_FRect &target) noexcept {
    if (eMouse->x >= target.x && // Left Side
        eMouse->x <= target.x + target.w && // Right Side
        eMouse->y >= target.y && // Upper Side
        eMouse->y <= target.y + target.h // Lower Side
    ) { 
        return true ;
    }
    
    return false ;
}

// Constructor
UI::UI(SDL_Renderer *rnd) : rnd(rnd) {}

// Destructor
UI::~UI() {
    // Text Cleanup
    
    if (textMainUITexture) {
        SDL_DestroyTexture(textMainUITexture) ;
        textMainUITexture = nullptr ;
    }
    
    if (textStart) {
        SDL_DestroyTexture(textStart) ;
        textStart = nullptr ;
    }
    
    if (textSettings) {
        SDL_DestroyTexture(textSettings) ;
        textSettings = nullptr ;
    }
    
    if (textCredits) {
        SDL_DestroyTexture(textCredits) ;
        textCredits = nullptr ;
    }
    
    if (textExit) {
        SDL_DestroyTexture(textExit) ;
        textExit = nullptr ;
    }
    
    // Button Cleanup
    if (btnBaseTexture) {
        SDL_DestroyTexture(btnBaseTexture) ;
        btnBaseTexture = nullptr ;
    }
    
    if (btnHoverTexture) {
        SDL_DestroyTexture(btnHoverTexture) ;
        btnHoverTexture = nullptr ;
    }
    
    if (btnPressedTexture) {
        SDL_DestroyTexture(btnPressedTexture) ;
        btnPressedTexture = nullptr ;
    }
    
    // Background Cleanup
    if (bgTexture) {
        SDL_DestroyTexture(bgTexture) ;
        bgTexture = nullptr ;
    }
    
    // Font Cleanup
    if (bFontOpened) {
        if (font) {
            TTF_CloseFont(font) ;
            font = nullptr ;
        }
    }
}

// Getters
bool UI::startRequested() const noexcept {
    return bStartRequest ;
}

bool UI::settingsRequested() const noexcept {
    return bSettingsRequest ;
}

bool UI::creditsRequested() const noexcept {
    return bCreditsRequest ;
}

bool UI::exitRequested() const noexcept {
    return bExitRequest ;
}

bool UI::getVisibility() const noexcept {
    return bVisible ;
}

// Setters
UI &UI::setRenderer(SDL_Renderer *&rnd) noexcept {
    if (!rnd) {
        SDL_Log("Provided Renderer is nullptr [%s]\n", __FUNCTION__) ;
    }
    
    this->rnd = rnd ;
    return *this ;
}

UI &UI::setFont(TTF_Font *&font) noexcept {
    if (!font) {
        SDL_Log("Provided font is nullptr [%s]\n", __FUNCTION__) ;
    } else {
        TTF_CloseFont(this->font) ;
        this->font = nullptr ;
        
        this->font = font ;
    }
    return *this ;
}

UI &UI::setVisibility(bool visible) noexcept {
    bVisible = visible ;
    return *this ;
}

UI &UI::setWindowSize(int width, int height) noexcept {
    if (width <= 0) {
        SDL_Log("Window Width Cannot be lower than zero [%s]\n\tWidth: [%d]\n\n", __FUNCTION__, width) ;
        return *this ;
    }
    
    if (height <= 0) {
        SDL_Log("Window Height Cannot be lower than zero [%s]\n\tHeight: [%d]\n\n", __FUNCTION__, height) ;
        return *this ;
    }
    
    wWidth = width ;
    wHeight = height ;
    return *this ;
}

UI &UI::setEventHandler(SDL_Event *evn) noexcept {
    this->evn = evn ;
    return *this ;
}

UI &UI::setCurrentUI(MenuUI menu) noexcept {
    eMenu = menu ;
    return *this ;
}

UI &UI::resetStartRequest() noexcept {
    bStartRequest = false ;
    return *this ;
}

UI &UI::resetSettingsRequest() noexcept {
    bSettingsRequest = false ;
    return *this ;
}

UI &UI::resetCreditsRequest() noexcept {
    bCreditsRequest = false ;
    return *this ;
}

UI &UI::resetExitRequest() noexcept {
    bExitRequest = false;
    return *this;
}

UI &UI::resetAllRequest() noexcept {
    bStartRequest = false ;
    bSettingsRequest = false ;
    bCreditsRequest = false ;
    bExitRequest = false ;
    return *this ;
}

// Text Setters
UI &UI::setTextStartString(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided Text is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sTextStart = text ;
    return *this ;
}

UI &UI::setTextSettingsString(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided Text is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sTextSettings = text ;
    return *this ;
}

UI &UI::setTextCreditsString(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided Text is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sTextCredits = text ;
    return *this ;
}

UI &UI::setTextExitString(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided Text is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sTextExit = text ;
    return *this ;
}

UI &UI::setTextMainUIString(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided Text is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sTextMainUI = text ;
    return *this ;
}

UI &UI::setTextStartLocation(int x, int y) noexcept {
    textStartRect.x = x ;
    textStartRect.y = y ;
    return *this ;
}

UI &UI::setTextSettingsLocation(int x, int y) noexcept {
    textSettingsRect.x = x ;
    textSettingsRect.y = y ;
    return *this ;
}

UI &UI::setTextCreditsLocation(int x, int y) noexcept {
    textCreditsRect.x = x ;
    textCreditsRect.y = y ;
    return *this ;
}

UI &UI::setTextExitLocation(int x, int y) noexcept {
    textExitRect.x = x ;
    textExitRect.y = y ;
    return *this ;
}

UI &UI::setTextMainUILocation(int x, int y) noexcept {
    
    textMainUIRect.x = x ;
    textMainUIRect.y = y ;    
    return *this ;
}

UI &UI::setFontSize(int size) noexcept {
    if (font) {
        TTF_SetFontSize(font, nFontSize) ;
    } else {
        nFontSize = size ;
    }
    
    return *this ;
}

UI &UI::openFont(std::string location) noexcept {
    if (font) {
        TTF_CloseFont(font) ;
        font = nullptr ;
    }
    
    font = TTF_OpenFont(location.c_str(), nFontSize) ;
        if (!font) {
            SDL_Log("Failed to open font [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
            return *this ;
        }
        
        bFontOpened = true ;
    return *this ;
}


// Button Texture Setters
UI &UI::setButtonBaseTextureLocation(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnBaseTextureLocation = location ;
    return *this ;
}

UI &UI::setButtonHoverTextureLocation(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnHoverTextureLocation = location ;
    return *this ;
}

UI &UI::setButtonPressedTextureLocation(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnPressedTextureLocation = location ;
    return  *this ;
}

UI &UI::setBgTextureLocation(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    bgTextureLocation = location ;
    return *this ;
}

// Button Size Setter
UI &UI::setButtonStartLocation(int x, int y) noexcept {
    btnStartRect.x = x ;
    btnStartRect.y = y ;
    return *this ;
}

UI &UI::setButtonSettingsLocation(int x, int y) noexcept {
    btnSettingsRect.x = x ;
    btnSettingsRect.y = y ;
    return *this ;
}

UI &UI::setButtonCreditsLocation(int x, int y) noexcept {
    btnCreditsRect.x = x ;
    btnCreditsRect.y = y ;
    return *this ;
}

UI &UI::setButtonExitLocation(int x, int y) noexcept {
    btnExitRect.x = x ;
    btnExitRect.y = y ;
    return *this ;
}

UI &UI::setBgSize(int width, int height) noexcept {
    bgMainUIRect.w = width ;
    bgMainUIRect.h = height ;
    return *this ;
}

// Audio Setter
UI &UI::setBackgroundAudio(float *volume) noexcept {
    if (!volume) {
        SDL_Log("Provided variable is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    fBgVolume = volume ;
    return *this ;
}

UI &UI::setSFXAudio(float *volume) noexcept {
    if (!volume) {
        SDL_Log("Provided variable is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    fSFXVolume = volume ;
    return *this ;
}

UI &UI::SetBackgroundTrack(MIX_Track *track) noexcept {
    if (!track) {
        SDL_Log("Provided track is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    bgTrack = track ;
    return *this ;
}

UI &UI::setSFXTrack(MIX_Track *track) noexcept {
    if (!track) {
        SDL_Log("Provided track is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sfxTrack = track ;
    return *this ;
}


// Functions
bool UI::init() {
    if (!rnd) {
        SDL_Log("Can't Initialize UI, Renderer is null [%s]: Call UI::setRenderer()\n", __FUNCTION__) ;
        return false ;
    }
    
    if (!evn) {
        SDL_Log("Can't Initialize UI, Event handler is null [%s]: Call UI::setEventHandler()\n", __FUNCTION__) ;
        return false ;
    }
    
    if (!loadTexts()) {
        bLoadFailed = true ;
        return false ;
    }
    
    if (!loadTextures()) {
        bLoadFailed = true ;
        return false ;
    }
    
    initSize() ;
    eMouse = &evn->button ;
    
    if (!initSettingsUI()) {
        bLoadSettingsFailed = true ;
        return false ;
    }
    
    if (!initCreditsUI()) {
        bLoadCreditsFailed = true ;
        return false ;
    }
    
    return true ;
}

void UI::update() {
    if (!bVisible || bLoadFailed) {
        return ;
    }
    
    switch(eMenu) {
        case MenuUI::MAIN: {
            switch(evn->type) {
                
                // Mouse Movement
                case SDL_EVENT_MOUSE_MOTION: {
                    if (mouseOnRect(btnStartRect)) {
                        bStartHovered = true ;
                    } else {
                        bStartHovered = false ;
                    }
                    
                    if (mouseOnRect(btnSettingsRect)) {
                        bSettingsHovered = true ;
                    } else {
                        bSettingsHovered = false ;
                    }
                    
                    if (mouseOnRect(btnCreditsRect)) {
                        bCreditsHovered = true ;
                    } else {
                        bCreditsHovered = false ;
                    }
                    
                    if (mouseOnRect(btnExitRect)) {
                        bExitHovered = true ;
                    } else {
                        bExitHovered = false ;
                    }
                    
                    break ;
                }
                
                case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                    if (eMouse->button == SDL_BUTTON_LEFT) {
                        if (mouseOnRect(btnStartRect)) {
                            bStartPressed = true ;
                        }
                        if (mouseOnRect(btnSettingsRect)) {
                            bSettingsPressed = true ;
                        }
                        if (mouseOnRect(btnCreditsRect)) {
                            bCreditsPressed = true ;
                        }
                        if (mouseOnRect(btnExitRect)) {
                            bExitPressed = true ;
                        }
                    }
                    break ;
                }
                
                case SDL_EVENT_MOUSE_BUTTON_UP: {
                    if (eMouse->button == SDL_BUTTON_LEFT) {
                        if (bStartPressed) {
                            bStartPressed = false ;
                            if (mouseOnRect(btnStartRect)) {
                                bStartRequest = true ;
                            }
                        }
                        
                        if (bSettingsPressed) {
                            bSettingsPressed = false ;
                            if (mouseOnRect(btnSettingsRect)) {
                                bSettingsRequest = true ;
                            }
                        }
                        
                        if (bCreditsPressed) {
                            bCreditsPressed = false ;
                            if (mouseOnRect(btnCreditsRect)) {
                                bCreditsRequest = true ;
                            }
                        }
                        
                        if (bExitPressed) {
                            bExitPressed = false ;
                            if (mouseOnRect(btnExitRect)) {
                                bExitRequest = true ;
                            }
                        }
                        
                    }
                    break ;
                }
                
                default: {
                    break ;
                }
            }
            
            
            if (bStartPressed) {
                btnStartTexture = btnPressedTexture ;
            } else if (bStartHovered) {
                btnStartTexture = btnHoverTexture ;
            } else {
                btnStartTexture = btnBaseTexture ;
            }
            
            if (bSettingsPressed) {
                btnSettingsTexture = btnPressedTexture ;
            } else if (bSettingsHovered) {
                btnSettingsTexture = btnHoverTexture ;
            } else {
                btnSettingsTexture = btnBaseTexture ;
            }
            
            if (bCreditsPressed) {
                btnCreditsTexture = btnPressedTexture ;
            } else if (bCreditsHovered) {
                btnCreditsTexture = btnHoverTexture ;
            }  else {
                btnCreditsTexture = btnBaseTexture ;
            }
            
            if (bExitPressed) {
                btnExitTexture = btnPressedTexture ;
            } else if (bExitHovered) {
                btnExitTexture = btnHoverTexture ;
            } else {
                btnExitTexture = btnBaseTexture ;
            }
            break ;
        }
        
        case MenuUI::SETTINGS: {
            if (bLoadSettingsFailed) [[unlikely]] {
                eMenu = MenuUI::MAIN ;
                break ;
            } else {
                sUI.update() ;
                if (sUI.exitRequest()) [[unlikely]] {
                    sUI.exitReset() ;
                    
                    eMenu = MenuUI::MAIN ;
                }
            }
            break ;
        }
        
        case MenuUI::CREDITS: {
            if (bLoadCreditsFailed) [[unlikely]] {
                eMenu = MenuUI::MAIN ;
                break ;
            } else {
                cUI.update() ;
                if (cUI.exitRequest()) {
                    cUI.exitReset() ;
                    
                    eMenu = MenuUI::MAIN ;
                }
            }
            break ;
        }
        
        [[unlikely]] default: {
            SDL_Log("Invalid enum [%s Int: %d]\n", __FUNCTION__, static_cast<int>(eMenu)) ;
            break ;
        }
    }
    
}

void UI::render() {
    if (!bVisible || bLoadFailed) {
        return ;
    }
    
    using enum MenuUI;
    switch(eMenu) {
        case MAIN: {
            // Background UI
            SDL_RenderTexture(rnd, bgTexture, nullptr, &bgMainUIRect) ;
            SDL_RenderTexture(rnd, textMainUITexture, nullptr, &textMainUIRect) ;
            
            // Start Rendering
            SDL_RenderTexture(rnd, btnStartTexture, nullptr, &btnStartRect) ;
            SDL_RenderTexture(rnd, textStart, nullptr, &textStartRect) ;
            // Settings Rendering
            SDL_RenderTexture(rnd, btnSettingsTexture, nullptr, &btnSettingsRect) ;
            SDL_RenderTexture(rnd, textSettings, nullptr, &textSettingsRect) ;
            // Credits Rendering
            SDL_RenderTexture(rnd, btnCreditsTexture, nullptr, &btnCreditsRect) ;
            SDL_RenderTexture(rnd, textCredits, nullptr, &textCreditsRect) ;
            // Exit Rendering
            SDL_RenderTexture(rnd, btnExitTexture, nullptr, &btnExitRect) ;
            SDL_RenderTexture(rnd, textExit, nullptr, &textExitRect) ;
            break ;
        }
        
        case SETTINGS: {
            sUI.render() ;
            break ;
        }
        
        case CREDITS: {
            cUI.render() ;
            break ;
        }
        
        [[unlikely]] default: {
            SDL_Log("Unexpected Enum menu: [%s | Int: %d]\n", __FUNCTION__, static_cast<int>(eMenu)) ;
            break ;
        }
    }
    
    
    
}