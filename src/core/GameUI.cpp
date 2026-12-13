#include "GameUI.hpp"

using namespace RunWick ;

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
    }
    this->font = font ;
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


UI &UI::setFontSize(int size) noexcept {
    nFontSize = size ;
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
    
    
    
    return true ;
}

void UI::update() {
    
}