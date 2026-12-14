#include "GameUI.hpp"

using namespace RunWick ;

// Private functions
bool UI::loadTexts() {
    if (!font) {
        SDL_Log("Font is null. Attempt to Open font\n") ;
        font = TTF_OpenFont("data/fonts/KaushanScript-Regular.otf", nFontSize) ;
        if (!font) {
            SDL_Log("Failed to open font [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
            return false ;
        }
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
    
    return true ;
}

bool UI::loadButtons() {
    
    return true ;
}


// Constructor
UI::UI(SDL_Renderer *rnd) : rnd(rnd) {}

// Destructor
UI::~UI() {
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
    
    if (btnStart) {
        SDL_DestroyTexture(btnStart) ;
        btnStart = nullptr ;
    }
    
    if (btnSettings) {
        SDL_DestroyTexture(btnSettings) ;
        btnSettings = nullptr ;
    }
    
    if (btnCredits) {
        SDL_DestroyTexture(btnCredits) ;
        btnCredits = nullptr ;
    }
    
    if (btnExit) {
        SDL_DestroyTexture(btnExit) ;
        btnExit = nullptr ;
    }
    
}


// Getters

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

UI &UI::setTextStartRect(SDL_FRect rect) noexcept {
    textStartRect = rect ;
    return *this ;
}

UI &UI::setTextSettingsRect(SDL_FRect rect) noexcept {
    textSettingsRect = rect ;
    return *this ;
}

UI &UI::setTextCreditsRect(SDL_FRect rect) noexcept {
    textCreditsRect = rect ;
    return *this ;
}

UI &UI::setTextExitRect(SDL_FRect rect) noexcept {
    textExitRect = rect ;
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
        
        font = TTF_OpenFont(location.c_str(), nFontSize) ;
        if (!font) {
            SDL_Log("Failed to open font [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        }
    }
    return *this ;
}


// Button Texture Setters
UI &UI::setButtonTextureLocation(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is Empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    buttonTextureLocation = location ;
    return *this ;
}

// UI &setButtonSettingsTextureLocation(std::string location) noexcept ;
// UI &setButtonCreditsTextureLocation(std::string location) noexcept ;
// UI &setButtonExitTextureLocation(std::string location) noexcept ;

// Button Size Setter
UI &UI::setButtonStartRect(SDL_FRect dstrect) noexcept {
    btnStartRect = dstrect ;
    return *this ;
}

UI &UI::setButtonSettingsRect(SDL_FRect dstrect) noexcept {
    btnSettingsRect = dstrect ;
    return *this ;
}

UI &UI::setButtonCreditsRect(SDL_FRect dstrect) noexcept {
    btnCreditsRect = dstrect ;
    return *this ;
}

UI &UI::setButtonExitRect(SDL_FRect dstrect) noexcept {
    btnExitRect = dstrect ;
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
        return false ;
    }
    
    if (!loadButtons()) {
        return false ;
    }
    
    return true ;
}

void UI::update() {
    if (bLoadFailed) [[unlikely]] {
        return ;
    }
    
    
}