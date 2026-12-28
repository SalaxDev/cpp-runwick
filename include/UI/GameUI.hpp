#ifndef GAMEUI_HPP
#define GAMEUI_HPP

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>

#include "CreditsUI.hpp"
#include "SettingsUI.hpp"

namespace RW {
    enum class MenuUI {
        MAIN, SETTINGS, CREDITS
    };
    
    class UI {
    private:
        // booleans
        bool bLoadFailed = false ;
        bool bVisible = true ;
        bool bFontOpened = false ;
        bool bLoadCreditsFailed = false ;
        bool bLoadSettingsFailed = false ;
        
        bool bStartRequest = false ;
        bool bSettingsRequest = false ;
        bool bCreditsRequest = false ;
        bool bExitRequest = false ;
        
        bool bStartHovered = false ;
        bool bStartPressed = false ;
        
        bool bSettingsHovered = false ;
        bool bSettingsPressed = false ;
        
        bool bCreditsHovered = false ;
        bool bCreditsPressed = false ;
        
        bool bExitHovered = false ;
        bool bExitPressed = false ;
        
        // UI Status
        MenuUI eMenu = MenuUI::MAIN ;
        
        // UI
        RW::SettingsUI sUI ;
        RW::CreditsUI cUI ;
        
        // Window Settings
        int wWidth, wHeight ;
        
        // SDL3 Variables
        SDL_Renderer *rnd = nullptr ;
        SDL_Event *evn = nullptr ;
        SDL_MouseButtonEvent *eMouse = nullptr ;
        
        // Textures
        SDL_Texture *textStart = nullptr ;
        SDL_Texture *textSettings = nullptr ;
        SDL_Texture *textCredits = nullptr ;
        SDL_Texture *textExit = nullptr ;
        SDL_Texture *textMainUITexture = nullptr ;
        
        SDL_Texture *btnStartTexture = nullptr ;
        SDL_Texture *btnSettingsTexture = nullptr ;
        SDL_Texture *btnCreditsTexture = nullptr ;
        SDL_Texture *btnExitTexture = nullptr ;
        
        SDL_Texture *btnBaseTexture = nullptr ;
        SDL_Texture *btnHoverTexture = nullptr ;
        SDL_Texture *btnPressedTexture = nullptr ;
        
        SDL_Texture *bgTexture = nullptr ;
        
        SDL_Surface *surf = nullptr ;
        
        // Text Strings
        std::string sTextStart = "Start" ;
        std::string sTextSettings = "Settings" ;
        std::string sTextCredits = "Credits" ;
        std::string sTextExit = "Exit" ;
        std::string sTextMainUI = "RunWick" ;
        
        // Colors
        //SDL_Color btnBaseColor = {100, 100, 100, 255} ;
        SDL_Color btnHoverColor = {200, 200, 200, 255} ;
        SDL_Color btnPressColor = {160, 160, 160, 255} ;
        SDL_Color textColor = {20, 40, 65, 255} ;
        
        // Button Size
        int btnWidth = 150, btnHeight = 80 ;
        
        SDL_FRect btnStartRect ; 
        SDL_FRect btnSettingsRect ; 
        SDL_FRect btnCreditsRect ; 
        SDL_FRect btnExitRect ; 
        SDL_FRect bgMainUIRect ;
        
        // Text Size
        SDL_FRect textStartRect ;
        SDL_FRect textSettingsRect ;
        SDL_FRect textCreditsRect ;
        SDL_FRect textExitRect ;
        
        SDL_FRect textMainUIRect ;
        
        // Locations
        
        // Button locations
        std::string btnBaseTextureLocation ;
        std::string btnHoverTextureLocation ;
        std::string btnPressedTextureLocation ;
        
        // Background location
        std::string bgTextureLocation ;
        
        // Audio (No cleanup)
        float *fBgVolume = nullptr ;
        float *fSFXVolume = nullptr ;
        MIX_Track *bgTrack = nullptr ;
        MIX_Track *sfxTrack = nullptr ;
        
        // Font
        TTF_Font *font = nullptr ;
        int nFontSize = 20 ;
        
        // Private functions
        bool loadTexts() ;
        bool loadTextures() ;
        void initSize() ;
        bool initSettingsUI() ;
        bool initCreditsUI() ;
        bool mouseOnRect(SDL_FRect &target) noexcept ;
    public:
        // Constructor
        UI(SDL_Renderer *rnd = nullptr) ;
        // Destructor
        ~UI() ;
        
        // Getters
        bool startRequested() const noexcept ;
        bool settingsRequested() const noexcept ;
        bool creditsRequested() const noexcept ;
        bool exitRequested() const noexcept ;
        bool getVisibility() const noexcept ;
        
        // Setters
        UI &setRenderer(SDL_Renderer *&rnd) noexcept ;
        UI &setFont(TTF_Font *&font) noexcept ;
        UI &setVisibility(bool visible) noexcept ;
        UI &setWindowSize(int width, int height) noexcept ;
        UI &setEventHandler(SDL_Event *evn) noexcept ;
        UI &setCurrentUI(MenuUI menu) noexcept ;
        
        UI &resetStartRequest() noexcept ;
        UI &resetSettingsRequest() noexcept ;
        UI &resetCreditsRequest() noexcept ;
        UI &resetExitRequest() noexcept ;
        UI &resetAllRequest() noexcept ;
        
        // Text Setters
        UI &setTextStartString(std::string text) noexcept ;
        UI &setTextSettingsString(std::string text) noexcept ;
        UI &setTextCreditsString(std::string text) noexcept ;
        UI &setTextExitString(std::string text) noexcept ;
        UI &setTextMainUIString(std::string text) noexcept ;
        
        UI &setTextStartLocation(int x, int y) noexcept ;
        UI &setTextSettingsLocation(int x, int y) noexcept ;
        UI &setTextCreditsLocation(int x, int y) noexcept ;
        UI &setTextExitLocation(int x, int y) noexcept ;
        UI &setTextMainUILocation(int x, int y) noexcept ;
        
        UI &setFontSize(int size) noexcept ;
        UI &openFont(std::string location) noexcept ;
        
        // Button Texture Location Setters
        UI &setButtonBaseTextureLocation(std::string location) noexcept ;
        UI &setButtonHoverTextureLocation(std::string location) noexcept ;
        UI &setButtonPressedTextureLocation(std::string location) noexcept ;
        
        // Background Texture Location
        UI &setBgTextureLocation(std::string location) noexcept ;
        
        // Button Size Setter
        UI &setButtonStartLocation(int x, int y) noexcept ;
        UI &setButtonSettingsLocation(int x, int y) noexcept ;
        UI &setButtonCreditsLocation(int x, int y) noexcept ;
        UI &setButtonExitLocation(int x, int y) noexcept ;
        UI &setBgSize(int width, int height) noexcept ;
        
        // Audio Setter
        UI &setBackgroundAudio(float *volume) noexcept ;
        UI &setSFXAudio(float *volume) noexcept ;
        UI &SetBackgroundTrack(MIX_Track *track) noexcept ;
        UI &setSFXTrack(MIX_Track *track) noexcept ;
        
        
        // Functions
        bool init() ;
        void update() ;
        void render() ;
    };
}

#endif // GAMEUI_HPP
