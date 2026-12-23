#include "SettingsUI.hpp"

#include <SDL3_image/SDL_image.h>
#include <cmath>
#include <format>

using namespace RW ;

// Button Actions
void SettingsUI::buttonIncreaseAction(MIX_Track *track, float *volume) {
    if (!track) {
        SDL_Log("Provided track is null. Cannot change volume [%s]\n", __FUNCTION__) ;
        return ;
    }
    
    *volume = (*volume + 0.1f <= 1.0f) ? *volume += 0.1f : 1.f ;
    
    if (MIX_GetTrackGain(track) != *volume)
        MIX_SetTrackGain(track, *volume) ;
}

void SettingsUI::buttonDecreaseAction(MIX_Track *track, float *volume) {
    if (!track) {
        SDL_Log("Provided track is null. Cannot change volume [%s]\n", __FUNCTION__) ;
        return ;
    }
    
    *volume = (*volume - 0.1f >= 0.0f) ? *volume -= 0.1f : 0.f ;
    
    if (MIX_GetTrackGain(track) != *volume)
        MIX_SetTrackGain(track, *volume) ;
}


// Private Functions
bool SettingsUI::initVars() {
  if (!rnd) {
    SDL_Log("Renderer is null [%s]\n", __FUNCTION__);
    return false;
  }

  if (!evn) {
    SDL_Log("Event handler is null [%s]\n", __FUNCTION__);
    return false;
  }

  eMouse = &evn->button;

  return true;
}

bool SettingsUI::initText() {
    if (!font) {
        openFont("data/fonts/Arimo-Regular.ttf") ;
        if (!font) {
            SDL_Log("Failed to open font [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
            bFontOpened = false ;
            return false ;
        }
    }
    
    // Text Increase Texture
    surf = TTF_RenderText_Blended(font, txtIncreaseString.c_str(), txtIncreaseString.length(), txtColor) ;
    if (!surf) {
        SDL_Log("Failed to create text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Set Size
    txtBgIncreaseRect.w = txtSFXIncreaseRect.w = surf->w ;
    txtBgIncreaseRect.h = txtSFXIncreaseRect.h = surf->h ;
    
    txtIncreaseTexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!txtIncreaseTexture) {
        SDL_Log("Failed to load Increase texture from surface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    
    // Text Decrease Texture
    surf = TTF_RenderText_Blended(font, txtDecreaseString.c_str(), txtDecreaseString.length(), txtColor) ;
    if (!surf) {
        SDL_Log("Failed to create text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Set Size
    txtBgDecreaseRect.w = txtSFXDecreaseRect.w = surf->w ;
    txtBgDecreaseRect.h = txtSFXDecreaseRect.h = surf->h ;

    txtDecreaseTexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!txtDecreaseTexture) {
        SDL_Log("Failed to load Decrease texture from surface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    
    // Text Bg Texture
    surf = TTF_RenderText_Blended(font, txtBgString.c_str(), txtBgString.length(), txtColor) ;
    if (!surf) {
        SDL_Log("Failed to create text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Set Size
    txtBgRect.w = surf->w ;
    txtBgRect.h = surf->h ;
    
    txtBgTexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!txtBgTexture) {
        SDL_Log("Failed to load Bg texture from surface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    // Text SFX Texture
    surf = TTF_RenderText_Blended(font, txtSFXString.c_str(), txtSFXString.length(), txtColor) ;
    if (!surf) {
        SDL_Log("Failed to create text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Set Size
    txtSFXRect.w = surf->w ;
    txtSFXRect.h = surf->h ;
    
    txtSFXTexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!txtSFXTexture) {
        SDL_Log("Failed to load SFX texture from surface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    
    setBgVolumeText(*fBgVolume) ;
    if (!txtBgVolumeTexture) {
        return false ;
    }
    
    setSFXVolumeText(*fSFXVolume) ;
    
    if (!txtSFXVolumeTexture) {
        return false ;
    }
    
    // Cleanup
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    // Text Back Texture
    surf = TTF_RenderText_Blended(font, txtBackString.c_str(), txtBackString.length(), txtColor) ;
    if (!surf) {
        SDL_Log("Failed to create text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Set Size
    txtBackRect.w = surf->w ;
    txtBackRect.h = surf->h ;
    
    txtBackTexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!txtBackTexture) {
        SDL_Log("Failed to load Back texture from surface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    // Cleanup
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    return true ;
}

bool SettingsUI::initButtons() {
    sbgTexture = IMG_LoadTexture(rnd, sbgPath.c_str()) ;
    if (!sbgTexture) {
        SDL_Log("Failed to load Settings UI Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    if (!btnBaseTexture) {
        SDL_Log("Button Base Texture is not set. Call SettingsUI::setButtonBaseTexture() [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    if (!btnHoverTexture) {
        SDL_Log("Button Hover Texture is not set. Call SettingsUI::setButtonHoverTexture() [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    if (!btnPressedTexture) {
        SDL_Log("Button Pressed Texture is not set. Call SettingsUI::setButtonPressedTexture() [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    btnBgIncreaseTexture = btnBaseTexture ;
    btnBgDecreaseTexture = btnBaseTexture ;
    btnSFXIncreaseTexture = btnBaseTexture ;
    btnSFXDecreaseTexture = btnBaseTexture ;
    btnBackTexture = btnBaseTexture ;
    
    return true ;
}

void SettingsUI::initSize() {
    // Set Button sizes
    btnBgIncreaseRect.w = btnBgDecreaseRect.w = btnSFXIncreaseRect.w = btnSFXDecreaseRect.w = btnWidth ;
    btnBgIncreaseRect.h = btnBgDecreaseRect.h = btnSFXIncreaseRect.h = btnSFXDecreaseRect.h = btnHeight ;
    
    // Center Background UI Alignment
    sbgRect.w = sbgWidth ;
    sbgRect.h = sbgHeight ;
    
    sbgRect.x = (nWinW - sbgRect.w) / 2.f ;
    sbgRect.y = (nWinH - sbgRect.h) / 2.f ;
    
    // Text Alignment
    txtBgRect.x = sbgRect.x + 20 ;
    txtBgRect.y = sbgRect.y + 50 ;
    
    txtSFXRect.x = sbgRect.x + 20 ;
    txtSFXRect.y = txtBgRect.y + 50 ;
    
    
    // Button Alignment
    
    // Background Button
    btnBgDecreaseRect.x = txtBgRect.x + txtBgRect.w + 30 ;
    btnBgDecreaseRect.y = txtBgRect.y - (btnBgDecreaseRect.h - txtBgRect.h) / 2.f ;
    
    btnBgIncreaseRect.x = btnBgDecreaseRect.x + btnBgDecreaseRect.w + 20 ;
    btnBgIncreaseRect.y = btnBgDecreaseRect.y ;
    
    // SFX Button
    btnSFXDecreaseRect.x = txtSFXRect.x + txtSFXRect.w + 30 ;
    btnSFXDecreaseRect.y = txtSFXRect.y - (btnSFXDecreaseRect.h - txtSFXRect.h) / 2.f ;
    
    btnSFXIncreaseRect.x = btnSFXDecreaseRect.x + btnSFXDecreaseRect.w + 20 ;
    btnSFXIncreaseRect.y = btnSFXDecreaseRect.y ;
    
    // Back Button
    btnBackRect.x = sbgRect.x + (sbgRect.w - btnBackRect.w) / 2.f ;
    btnBackRect.y = sbgRect.y + (sbgRect.h - btnBackRect.h) - 20 ;
    
    // Center Button Text Alignment
    
    // Background
    txtBgIncreaseRect.x = btnBgIncreaseRect.x + (btnBgIncreaseRect.w - txtBgIncreaseRect.w) / 2.f ;
    txtBgIncreaseRect.y = btnBgIncreaseRect.y + (btnBgIncreaseRect.h - txtBgIncreaseRect.h) / 2.f ;
    
    txtBgDecreaseRect.x = btnBgDecreaseRect.x + (btnBgDecreaseRect.w - txtBgDecreaseRect.w) / 2.f ;
    txtBgDecreaseRect.y = btnBgDecreaseRect.y + (btnBgDecreaseRect.h - txtBgDecreaseRect.h) / 2.f ;
    
    // SFX
    txtSFXIncreaseRect.x = btnSFXIncreaseRect.x + (btnSFXIncreaseRect.w - txtSFXIncreaseRect.w) / 2.f ;
    txtSFXIncreaseRect.y = btnSFXIncreaseRect.y + (btnSFXIncreaseRect.h - txtSFXIncreaseRect.h) / 2.f ;
    
    txtSFXDecreaseRect.x = btnSFXDecreaseRect.x + (btnSFXDecreaseRect.w - txtSFXDecreaseRect.w) / 2.f ;
    txtSFXDecreaseRect.y = btnSFXDecreaseRect.y + (btnSFXDecreaseRect.h - txtSFXDecreaseRect.h) / 2.f ;
    
    // Back
    txtBackRect.x = btnBackRect.x + (btnBackRect.w - txtBackRect.w) / 2.f ;
    txtBackRect.y = btnBackRect.y + (btnBackRect.h - txtBackRect.h) / 2.f ;
    
    // Text Volume Alignment
    
    // Background
    txtBgVolumeRect.x = btnBgIncreaseRect.x + btnBgIncreaseRect.w + 50 ;
    txtBgVolumeRect.y = txtBgIncreaseRect.y ;
    
    // SFX
    txtSFXVolumeRect.x = btnSFXIncreaseRect.x + btnSFXIncreaseRect.w + 50 ;
    txtSFXVolumeRect.y = txtSFXIncreaseRect.y ;
    return ;
}

bool SettingsUI::mouseOnRect(const SDL_FRect &tar) const noexcept {
    if (eMouse->x >= tar.x && // Left Side
        eMouse->x <= tar.x + tar.w && // Right Side
        eMouse->y >= tar.y && // Upper Side
        eMouse->y <= tar.y + tar.h // Lower Side
    ) {
        return true ;
    }
    
    return false ;
}

// Constructor
SettingsUI::SettingsUI(SDL_Renderer *rnd) : rnd(rnd) {}
// Destructor
SettingsUI::~SettingsUI() {
    if (sbgTexture) {
        SDL_DestroyTexture(sbgTexture) ;
        sbgTexture = nullptr ;
    }
    
    if (txtIncreaseTexture) {
        SDL_DestroyTexture(txtIncreaseTexture) ;
        txtIncreaseTexture = nullptr ;
    }
    
    if (txtDecreaseTexture) {
        SDL_DestroyTexture(txtDecreaseTexture) ;
        txtDecreaseTexture = nullptr ;
    }
    
    if (txtBgTexture) {
        SDL_DestroyTexture(txtBgTexture) ;
        txtBgTexture = nullptr ;
    }
    
    if (txtSFXTexture) {
        SDL_DestroyTexture(txtSFXTexture) ;
        txtSFXTexture = nullptr ;
    }
    
    if (txtBgVolumeTexture) {
        SDL_DestroyTexture(txtBgVolumeTexture) ;
        txtBgVolumeTexture = nullptr ;
    }
    
    if (txtSFXVolumeTexture) {
        SDL_DestroyTexture(txtSFXVolumeTexture) ;
        txtSFXVolumeTexture = nullptr ;
    }
    
    if (txtBackTexture) {
        SDL_DestroyTexture(txtBackTexture) ;
        txtBackTexture = nullptr ;
    }
    
    if (bFontOpened && font) {
        TTF_CloseFont(font) ;
        font = nullptr ;
    }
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

SettingsUI &SettingsUI::setWindowSize(const int winW, const int winH) noexcept {
    if (winW <= 0) {
        SDL_Log("Window width can't be lower than 1 [%s]\n", __FUNCTION__) ;
    } else {
        nWinW = winW ;
    }
    
    if (winH <= 0) {
        SDL_Log("Window height can't be lower than 1 [%s]\n", __FUNCTION__) ;
    } else {
        nWinH = winH ;
    }
    
    return *this ;
}

SettingsUI &SettingsUI::exitReset() noexcept {
    bExitRequest = false ;
    return *this ;
}

// UI Background
SettingsUI &SettingsUI::setUIBackgroundPath(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sbgPath = location ;
    return *this ;
}


SettingsUI &SettingsUI::setUIBackgroundSize(const int width, const int height) noexcept {
    if (width <= 0) {
        SDL_Log("Provided width can't be lower or equal to 0 [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    if (height <= 0) {
        SDL_Log("Provided height can't be lower or equal to 0 [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sbgWidth = width ;
    sbgHeight = height ;
    return *this ;
}

// Button Animation
SettingsUI &SettingsUI::setButtonBaseTexture(SDL_Texture *button) noexcept {
  if (!button) {
    SDL_Log("Provided button is null [%s]\n", __FUNCTION__);
    return *this;
  }

  btnBaseTexture = button;
  return *this;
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

SettingsUI &SettingsUI::setButtonSize(const int width, const int height) noexcept {
    btnWidth = width ;
    btnHeight = height ;
    return *this ;
}

// Font
SettingsUI &SettingsUI::setFont(TTF_Font *font) noexcept {
    if (!font) {
        SDL_Log("Provided font is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    if (this->font == font) {
        SDL_Log("Provided font is duplicated [%s]\n", __FUNCTION__) ;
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
    if (font && bFontOpened) {
        TTF_CloseFont(font) ;
        bFontOpened = false ;
    }
    
    font = nullptr ;
    
    font = TTF_OpenFont(location.c_str(), nFontSize) ;
    bFontOpened = true ;
    return *this ;
}

SettingsUI &SettingsUI::setFontSize(const int size) noexcept {
    nFontSize = size ;
    if (font) {
        TTF_SetFontSize(font, nFontSize) ;
    }
    return *this ;
}

// Text
SettingsUI &SettingsUI::setIncreaseText(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    txtIncreaseString = text ;
    return *this ;
}

SettingsUI &SettingsUI::setDecreaseText(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    txtDecreaseString = text ;
    return *this ;
}


SettingsUI &SettingsUI::setBgText(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    txtBgString = text ;
    return *this ;
}

SettingsUI &SettingsUI::setSFXText(std::string text) noexcept {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    txtSFXString = text ;
    return *this ;
}


SettingsUI &SettingsUI::setBgVolumeText(const float volume) noexcept {
    txtBgVolumeString = std::format("%{}", static_cast<int>(std::round(volume * 100))) ;
    
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    surf = TTF_RenderText_Blended(font, txtBgVolumeString.c_str(), txtBgVolumeString.length(), txtColor) ;
    if (!surf) {
        SDL_Log("Failed to create Text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return *this ;
    }
    
    txtBgVolumeRect.w = surf->w ;
    txtBgVolumeRect.h = surf->h ;
    
    if (txtBgVolumeTexture) {
        SDL_DestroyTexture(txtBgVolumeTexture) ;
        txtBgVolumeTexture = nullptr ;
    }
    
    txtBgVolumeTexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!txtBgVolumeTexture) {
        SDL_Log("Failed to create texture from surface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return *this ;
    }
    
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    return *this ;
}

SettingsUI &SettingsUI::setSFXVolumeText(const float volume) noexcept {
    txtSFXVolumeString = std::format("%{}", static_cast<int>(std::round(volume * 100))) ;
    
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    surf = TTF_RenderText_Blended(font, txtSFXVolumeString.c_str(), txtSFXVolumeString.length(), txtColor) ;
    if (!surf) {
        SDL_Log("Failed to create Text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return *this ;
    }
    
    txtSFXVolumeRect.w = surf->w ;
    txtSFXVolumeRect.h = surf->h ;
    
    if (txtSFXVolumeTexture) {
        SDL_DestroyTexture(txtSFXVolumeTexture) ;
        txtSFXVolumeTexture = nullptr ;
    }
    
    txtSFXVolumeTexture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!txtSFXVolumeTexture) {
        SDL_Log("Failed to create texture from surface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return *this ;
    }
    
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    return *this ;
    
    
    return *this ;
}

SettingsUI &SettingsUI::setBackgroundAudio(float *volume) noexcept {
    if (!volume) {
        SDL_Log("Provided variable is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    fBgVolume = volume ;
    
    return *this ;
}

SettingsUI &SettingsUI::setSFXAudio(float *volume) noexcept {
    if (!volume) {
        SDL_Log("Provided variable is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    fSFXVolume = volume ;
    
    return *this ;
}

SettingsUI &SettingsUI::SetBackgroundTrack(MIX_Track *track) noexcept {
    if (!track) {
        SDL_Log("Provided track is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    bgTrack = track ;
    
    return *this ;
}

SettingsUI &SettingsUI::setSFXTrack(MIX_Track *track) noexcept {
    if (!track) {
        SDL_Log("Provided track is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sfxTrack = track ;
    
    return *this ;
}

// Getters
bool SettingsUI::exitRequest() const noexcept {
    return bExitRequest ;
}

// Functions
bool SettingsUI::init() {
    if (!initVars()) {
        return false ;
    }
    
    if (!initText()) {
        return false ;
    }
    
    if (!initButtons()) {
        return false ;
    }
    
    initSize() ;
    
    return true ;
}

void SettingsUI::update() {
    switch(evn->type) {
        
        // Mouse Movement
        case SDL_EVENT_MOUSE_MOTION: {
            if (mouseOnRect(btnBgIncreaseRect)) {
                bBtnBgIncreaseHovered = true ;
            } else {
                bBtnBgIncreaseHovered = false ;
            }
            
            if (mouseOnRect(btnBgDecreaseRect)) {
                bBtnBgDecreaseHovered = true ;
            } else {
                bBtnBgDecreaseHovered = false ;
            }
            
            if (mouseOnRect(btnSFXIncreaseRect)) {
                bBtnSFXIncreaseHovered = true ;
            } else {
                bBtnSFXIncreaseHovered = false ;
            }
            
            if (mouseOnRect(btnSFXDecreaseRect)) {
                bBtnSFXDecreaseHovered = true ;
            } else {
                bBtnSFXDecreaseHovered = false ;
            }
            
            if (mouseOnRect(btnBackRect)) {
                bBtnBackHovered = true ;
            } else {
                bBtnBackHovered = false ;
            }
            
            
            
            break ;
        }
        
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if (eMouse->button == SDL_BUTTON_LEFT) {
                
                if (mouseOnRect(btnBgIncreaseRect)) {
                    bBtnBgIncreasePressed = true ;
                }
                
                if (mouseOnRect(btnBgDecreaseRect)) {
                    bBtnBgDecreasePressed = true ;
                }
                
                if (mouseOnRect(btnSFXIncreaseRect)) {
                    bBtnSFXIncreasePressed = true ;
                }
                
                if (mouseOnRect(btnSFXDecreaseRect)) {
                    bBtnSFXDecreasePressed = true ;
                }
                
                if (mouseOnRect(btnBackRect)) {
                    bBtnBackPressed = true ;
                }
            }
            
            break ;
        }
        
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            
            if (bBtnBgIncreasePressed) {
                bBtnBgIncreasePressed = false ;
                if (mouseOnRect(btnBgIncreaseRect)) {
                    buttonIncreaseAction(bgTrack, fBgVolume) ;
                    setBgVolumeText(*fBgVolume) ;
                }
            }
            
            if (bBtnBgDecreasePressed) {
                bBtnBgDecreasePressed = false ;
                if (mouseOnRect(btnBgDecreaseRect)) {
                    buttonDecreaseAction(bgTrack, fBgVolume) ;
                    setBgVolumeText(*fBgVolume) ;
                }
            }
            
            if (bBtnSFXIncreasePressed) {
                bBtnSFXIncreasePressed = false ;
                if (mouseOnRect(btnSFXIncreaseRect)) {
                    buttonIncreaseAction(sfxTrack, fSFXVolume) ;
                    setSFXVolumeText(*fSFXVolume) ;
                }
            }
            
            if (bBtnSFXDecreasePressed) {
                bBtnSFXDecreasePressed = false ;
                if (mouseOnRect(btnSFXDecreaseRect)) {
                    buttonDecreaseAction(sfxTrack, fSFXVolume) ;
                    setSFXVolumeText(*fSFXVolume) ;
                }
            }
            
            if (bBtnBackPressed) {
                bBtnBackPressed = false ;
                if (mouseOnRect(btnBackRect)) {
                    bExitRequest = true ;
                }
            }
            
            break ;
        }
        
        default: {
            break ;
        }
    }
    
    
    if (bBtnBgIncreasePressed) {
        btnBgIncreaseTexture = btnPressedTexture ;
    } else if (bBtnBgIncreaseHovered) {
        btnBgIncreaseTexture = btnHoverTexture ;
    } else {
        btnBgIncreaseTexture = btnBaseTexture ;
    }
    
    if (bBtnBgDecreasePressed) {
        btnBgDecreaseTexture = btnPressedTexture ;
    } else if (bBtnBgDecreaseHovered) {
        btnBgDecreaseTexture = btnHoverTexture ;
    } else {
        btnBgDecreaseTexture = btnBaseTexture ;
    }
    
    if (bBtnSFXIncreasePressed) {
        btnSFXIncreaseTexture = btnPressedTexture ;
    } else if (bBtnSFXIncreaseHovered) {
        btnSFXIncreaseTexture = btnHoverTexture ;
    } else {
        btnSFXIncreaseTexture = btnBaseTexture ;
    }
    
    if (bBtnSFXDecreasePressed) {
        btnSFXDecreaseTexture = btnPressedTexture ;
    } else if (bBtnSFXDecreaseHovered) {
        btnSFXDecreaseTexture = btnHoverTexture ;
    } else {
        btnSFXDecreaseTexture = btnBaseTexture ;
    }
    
    
    if (bBtnBackPressed) {
        btnBackTexture = btnPressedTexture ;
    } else if (bBtnBackHovered) {
        btnBackTexture = btnHoverTexture ;
    } else {
        btnBackTexture = btnBaseTexture ;
    }
}

void SettingsUI::render() {
    
    // UI Background
    SDL_RenderTexture(rnd, sbgTexture, nullptr, &sbgRect) ;
    
    // Audio Text
    SDL_RenderTexture(rnd, txtBgTexture, nullptr, &txtBgRect) ;
    SDL_RenderTexture(rnd, txtSFXTexture, nullptr, &txtSFXRect) ;
    
    // Buttons
    
    // Background Button
    SDL_RenderTexture(rnd, btnBgDecreaseTexture, nullptr, &btnBgDecreaseRect) ;
    SDL_RenderTexture(rnd, btnBgIncreaseTexture, nullptr, &btnBgIncreaseRect) ;
    
    // SFX Button
    SDL_RenderTexture(rnd, btnSFXIncreaseTexture, nullptr, &btnSFXIncreaseRect) ;
    SDL_RenderTexture(rnd, btnSFXDecreaseTexture, nullptr, &btnSFXDecreaseRect) ;
    
    // Back Button
    SDL_RenderTexture(rnd, btnBackTexture, nullptr, &btnBackRect) ;
    
    // Texts
    
    // Background Text
    SDL_RenderTexture(rnd, txtDecreaseTexture, nullptr, &txtBgDecreaseRect) ;
    SDL_RenderTexture(rnd, txtIncreaseTexture, nullptr, &txtBgIncreaseRect) ;
    
    // SFX Text
    SDL_RenderTexture(rnd, txtIncreaseTexture, nullptr, &txtSFXIncreaseRect) ;
    SDL_RenderTexture(rnd, txtDecreaseTexture, nullptr, &txtSFXDecreaseRect) ;
    
    // Text Volume Percentage
    SDL_RenderTexture(rnd, txtBgVolumeTexture, nullptr, &txtBgVolumeRect) ;
    SDL_RenderTexture(rnd, txtSFXVolumeTexture, nullptr, &txtSFXVolumeRect) ;
    
    // Back Text
    SDL_RenderTexture(rnd, txtBackTexture, nullptr, &txtBackRect) ;
}