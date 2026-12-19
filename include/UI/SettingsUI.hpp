#ifndef SETTINGSUI_HPP
#define SETTINGSUI_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

namespace RW {
    class SettingsUI {
    private:
        // Booleans
        bool bLoadFailed = false ;
        bool bFontOpened = false ;
        
        // SDL Variables
        SDL_Renderer *rnd = nullptr ;
        SDL_Event *evn = nullptr ;
        SDL_MouseButtonEvent *eMouse = nullptr ;
        
        // Textures
        
        // Button Textures
        SDL_Texture *btnInceraseTexture = nullptr ;
        SDL_Texture *btnDecreaseTexture = nullptr ;
        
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
        
        SDL_Surface *surf = nullptr ;
        
        // Text Strings
        std::string txtBgString ;
        // TODO: Add text strings
        // Font
        TTF_Font *font = nullptr ;
        int nFontSize = 20 ;
        
        
        // Size
        SDL_FRect btnIncreaseRect ;
        SDL_FRect btnDecreaseRect ;
        
        SDL_FRect txtIncreaseRect ;
        SDL_FRect txtDecreaseRect ;
        
        SDL_FRect txtBgRect ;
        SDL_FRect txtSFXRect ;
        
        SDL_FRect txtBgVolumeRect ;
        SDL_FRect txtSFXVolumeRect ;
        
        // Color
        SDL_Color txtColor = {250, 230, 245, 255} ;
        
        // Private Functions
        bool initVars() ;
        bool initText() ;
        bool initButtons() ;
        void initSize() ;
    public:
        // Constructor
        SettingsUI(SDL_Renderer *rnd = nullptr) ;
        // Destructor
        ~SettingsUI() ;
        
        // Setters
        SettingsUI &setRenderer(SDL_Renderer *rnd) noexcept ;
        SettingsUI &setEventHandler(SDL_Event *evn) noexcept ;
        
        
        // Button Animation
        SettingsUI &setButtonBaseTexture(SDL_Texture *button) noexcept ;
        SettingsUI &setButtonHoverTexture(SDL_Texture *button) noexcept ;
        SettingsUI &setButtonPressedTexture(SDL_Texture *button) noexcept ;
        
        // Font
        SettingsUI &setFont(TTF_Font *font) noexcept ;
        SettingsUI &openFont(std::string location) noexcept ;
        SettingsUI &setFontSize(const int size) noexcept ;
        
        // Text
        SettingsUI &setIncreaseText(std::string text) noexcept ;
        SettingsUI &setDecreaseText(std::string text) noexcept ;
        
        SettingsUI &setBgText(std::string text) noexcept ;
        SettingsUI &setSFXText(std::string text) noexcept ;
        
        SettingsUI &setBgVolumeText(std::string text) noexcept ;
        SettingsUI &setSFXVolumeText(std::string text) noexcept ;
        
        // Getters
        
        // Functions
        bool init() ;
        void update() ;
        void render() ;
    };
}

#endif // SETTINGSUI_HPP
