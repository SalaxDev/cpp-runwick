#ifndef SETTINGSUI_HPP
#define SETTINGSUI_HPP

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>

namespace RW {
    class SettingsUI {
    private:
        // Booleans
        bool bFontOpened = false ;
        bool bExitRequest = false ;
        
        bool bBtnBgIncreaseHovered = false ;
        bool bBtnBgDecreaseHovered = false ;
        bool bBtnSFXIncreaseHovered = false ;
        bool bBtnSFXDecreaseHovered = false ;
        bool bBtnBackHovered = false ;
        
        bool bBtnBgIncreasePressed = false ;
        bool bBtnBgDecreasePressed = false ;
        bool bBtnSFXIncreasePressed = false ;
        bool bBtnSFXDecreasePressed = false ;
        bool bBtnBackPressed = false ;
        
        // SDL Variables
        SDL_Renderer *rnd = nullptr ;
        SDL_Event *evn ;
        SDL_MouseButtonEvent *eMouse = nullptr ;
        
        // Textures
        SDL_Texture *sbgTexture = nullptr ;
        
        // Button Textures (No Cleanup)
        SDL_Texture *btnBgIncreaseTexture = nullptr ;
        SDL_Texture *btnBgDecreaseTexture = nullptr ;
        
        SDL_Texture *btnSFXIncreaseTexture = nullptr ;
        SDL_Texture *btnSFXDecreaseTexture = nullptr ;
        
        SDL_Texture *btnBackTexture = nullptr ;
        
        
        // No Cleanup - These will be pointed to existed Button in GameUI
        SDL_Texture *btnBaseTexture = nullptr ;
        SDL_Texture *btnHoverTexture = nullptr ;
        SDL_Texture *btnPressedTexture = nullptr ;
        
        
        // Text Textures
        SDL_Texture *txtIncreaseTexture = nullptr ;
        SDL_Texture *txtDecreaseTexture = nullptr ;
        
        SDL_Texture *txtBgTexture = nullptr ;
        SDL_Texture *txtSFXTexture = nullptr ;
        
        SDL_Texture *txtBgVolumeTexture = nullptr ;
        SDL_Texture *txtSFXVolumeTexture = nullptr ;
        
        SDL_Texture *txtBackTexture = nullptr ;
        
        SDL_Surface *surf = nullptr ;
        
        // Texture location
        std::string sbgPath ;
        
        // Text Strings
        std::string txtIncreaseString = "+" ;
        std::string txtDecreaseString = "-" ;
        
        std::string txtBgString = "Background" ;
        std::string txtSFXString = "SFX" ;
        
        std::string txtBgVolumeString ;
        std::string txtSFXVolumeString ;
        
        std::string txtBackString = "Back" ;
        
        // Font
        TTF_Font *font = nullptr ;
        int nFontSize = 20 ;
        
        
        // Size
        SDL_FRect btnBgIncreaseRect ;
        SDL_FRect btnBgDecreaseRect ;
        
        SDL_FRect btnSFXIncreaseRect ;
        SDL_FRect btnSFXDecreaseRect ;
        SDL_FRect btnBackRect = {0, 0, 80, 50} ;
        
        SDL_FRect sbgRect ;
        
        int btnWidth = 150, btnHeight = 80 ;
        int sbgWidth = 800, sbgHeight = 550 ; 
        int nWinW, nWinH ;
        
        SDL_FRect txtBgIncreaseRect ;
        SDL_FRect txtBgDecreaseRect ;
        
        SDL_FRect txtSFXIncreaseRect ;
        SDL_FRect txtSFXDecreaseRect ;
        
        SDL_FRect txtBgRect ;
        SDL_FRect txtSFXRect ;
        
        SDL_FRect txtBgVolumeRect ;
        SDL_FRect txtSFXVolumeRect ;
        
        SDL_FRect txtBackRect ;
        
        // Color
        SDL_Color txtColor = {30, 10, 20, 255} ;
        
        // Audio (No cleanup)
        float *fBgVolume = nullptr ;
        float *fSFXVolume = nullptr ;
        MIX_Track *bgTrack = nullptr ;
        MIX_Track *sfxTrack = nullptr ;
        
        
        
        // Button Actions
        void buttonIncreaseAction(MIX_Track *track, float *volume) ;
        void buttonDecreaseAction(MIX_Track *track, float *volume) ;
        
        // Private Functions
        bool initVars() ;
        bool initText() ;
        bool initButtons() ;
        void initSize() ;
        bool mouseOnRect(const SDL_FRect &tar) const noexcept ;
    public:
        // Constructor
        SettingsUI(SDL_Renderer *rnd = nullptr) ;
        // Destructor
        ~SettingsUI() ;
        
        // Setters
        SettingsUI &setRenderer(SDL_Renderer *rnd) noexcept ;
        SettingsUI &setEventHandler(SDL_Event *evn) noexcept ;
        SettingsUI &setWindowSize(const int winW, const int winH) noexcept ;
        SettingsUI &exitReset() noexcept ;
        
        // UI Background
        SettingsUI &setUIBackgroundPath(std::string location) noexcept ;
        SettingsUI &setUIBackgroundSize(const int width, const int height) noexcept ;
        
        // Button
        SettingsUI &setButtonBaseTexture(SDL_Texture *button) noexcept ;
        SettingsUI &setButtonHoverTexture(SDL_Texture *button) noexcept ;
        SettingsUI &setButtonPressedTexture(SDL_Texture *button) noexcept ;
        SettingsUI &setButtonSize(const int width, const int height) noexcept ;
        
        // Font
        SettingsUI &setFont(TTF_Font *font) noexcept ;
        SettingsUI &openFont(std::string location) noexcept ;
        SettingsUI &setFontSize(const int size) noexcept ;
        
        // Text
        SettingsUI &setIncreaseText(std::string text) noexcept ;
        SettingsUI &setDecreaseText(std::string text) noexcept ;
        
        SettingsUI &setBgText(std::string text) noexcept ;
        SettingsUI &setSFXText(std::string text) noexcept ;
        
        SettingsUI &setBgVolumeText(const float volume) noexcept ;
        SettingsUI &setSFXVolumeText(const float volume) noexcept ;
        
        // Audio Setter
        SettingsUI &setBackgroundAudio(float *volume) noexcept ;
        SettingsUI &setSFXAudio(float *volume) noexcept ;
        SettingsUI &SetBackgroundTrack(MIX_Track *track) noexcept ;
        SettingsUI &setSFXTrack(MIX_Track *track) noexcept ;
        
        // Getters
        bool exitRequest() const noexcept ;
        
        // Functions
        bool init() ;
        void update() ;
        void render() ;
    };
}

#endif // SETTINGSUI_HPP
