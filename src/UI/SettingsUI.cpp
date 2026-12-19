#include "SettingsUI.hpp"

using namespace RW ;

// Constructor
SettingsUI::SettingsUI(SDL_Renderer *rnd) : rnd(rnd) {}
// Destructor
SettingsUI::~SettingsUI() {
    
}

// Setters
SettingsUI &SettingsUI::setRenderer(SDL_Renderer *rnd) noexcept {
    if (!rnd) {
        SDL_Log("Provided Renderer is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->rnd = rnd ;
    return *this ;
}

SettingsUI &SettingsUI::setEventHandler(SDL_Event *evn) noexcept {
    if (!evn) {
        SDL_Log("Provided event handler is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->evn = evn ;
    return *this ;
}

// Button Animation
SettingsUI &SettingsUI::setButtonBaseTexture(SDL_Texture *button) noexcept {
    if (!button) {
        SDL_Log("Provided button is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnBaseTexture = button ;
    return *this ;
}

SettingsUI &SettingsUI::setButtonHoverTexture(SDL_Texture *button) noexcept {
    if (!button) {
        SDL_Log("Provided button is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnHoverTexture = button ;
    return *this ;
}

SettingsUI &SettingsUI::setButtonPressedTexture(SDL_Texture *button) noexcept {
    if (!button) {
        SDL_Log("Provided button is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnPressedTexture = button ;
    return *this ;
}

// Font
SettingsUI &SettingsUI::setFont(TTF_Font *font) noexcept {
    if (!font) {
        SDL_Log("Provided font is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    if (this->font && bFontOpened) {
        TTF_CloseFont(this->font) ;
        bFontOpened = false ;
    }
    
    this->font = nullptr ;
    this->font = font ;
    return *this ;
}

SettingsUI &SettingsUI::openFont(std::string location) noexcept {
    if (font) {
        if (bFontOpened) {
            TTF_CloseFont(font) ;
        }
        font = nullptr ;
    }
    
    TTF_OpenFont(location.c_str(), nFontSize) ;
    bFontOpened = true ;
    return *this ;
}

RW::SettingsUI &RW::SettingsUI::setFontSize(const int size) noexcept {
    nFontSize = size ;
    if (font) {
        TTF_SetFontSize(font, nFontSize) ;
    }
    
    return *this ;
}

// Text
SettingsUI &SettingsUI::setIncreaseText(std::string text) noexcept {
    
    return *this ;
}

SettingsUI &SettingsUI::setDecreaseText(std::string text) noexcept {
    
    return *this ;
}


SettingsUI &SettingsUI::setBgText(std::string text) noexcept {
    
    return *this ;
}

SettingsUI &SettingsUI::setSFXText(std::string text) noexcept {
    
    return *this ;
}


SettingsUI &SettingsUI::setBgVolumeText(std::string text) noexcept {
    
    return *this ;
}

SettingsUI &SettingsUI::setSFXVolumeText(std::string text) noexcept {
    
    return *this ;
}

// Getters



// Functions
bool SettingsUI::init() {
    return true ;
}

void SettingsUI::update() {
    
}

void SettingsUI::render() {
    
}