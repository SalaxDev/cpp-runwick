#include "CreditsUI.hpp"
#include "CreditsUI.hpp"


using namespace RW ;
using CUI = CreditsUI ;

// Text Handler struct
struct TextHandler::impl {
    SDL_FRect rect = {0, 0, 0, 0} ;
    SDL_Color color = {255, 255, 255, 255} ;
    SDL_Texture *texture = nullptr ;
    std::string text ;
    
    impl() {} ;
    ~impl() {
        if (texture) {
            SDL_DestroyTexture(texture) ;
            texture = nullptr ;
        }
    };
};

// Constructor
TextHandler::TextHandler() : pImpl(new (std::nothrow) impl) {
    if (!pImpl) {
        SDL_Log("Failed to create Implementation in TextHandler [%s]\n", __FUNCTION__) ;
        bInitFailed = true ;
        return ;
    }
}

// Destructor
TextHandler::~TextHandler() {
    if (pImpl) {
        delete pImpl ;
        pImpl = nullptr ;
    }
}

TextHandler &TextHandler::centerX() noexcept {
    if (bInitFailed) [[unlikely]] {
        return *this ;
    }
    
    if (!pImpl->texture) {
        SDL_Log("Call loadText(...) before center alignment") ;
        return *this ;
    }
    
    pImpl->rect.x = wSize.x + (wSize.w - pImpl->rect.w) / 2.f ;
    
    return *this ;
}

TextHandler &TextHandler::loadText(TTF_Font *font, SDL_Surface *&surf, SDL_Renderer *&rnd) noexcept {
    if (bInitFailed) [[unlikely]] {
        return *this ;
    }
    
    if (rnd) {
        SDL_Log("Provided renderer is null [%s]\n", __FUNCTION__) ;
        bInitFailed = true ;
        return *this ;
    }
    
    if (!font) {
        SDL_Log("Provided Font is null [%s]\n", __FUNCTION__) ;
        bInitFailed = true ;
        return *this ;
    }
    
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    surf = TTF_RenderText_Blended(font, pImpl->text.c_str(), pImpl->text.length(), pImpl->color) ;
    if (!surf) {
        SDL_Log("Failed to create text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bInitFailed = true ;
        return *this ;
    }
    
    // Size set
    pImpl->rect.w = surf->w ;
    pImpl->rect.h = surf->h ;
    
    
    if (pImpl->texture) {
        SDL_DestroyTexture(pImpl->texture) ;
        pImpl->texture = nullptr ;
    }
    
    // Surface to texture
    pImpl->texture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!pImpl->texture) {
        SDL_Log("Failed to load texture from srface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bInitFailed = true ;
        return *this ;
    }
    
    // Cleanuo
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    
    return *this ;
}

// Button Handler struct
struct ButtonHandler::impl {
    SDL_FRect rect ;
    TextHandler 
};

// Constructor
ButtonHandler::ButtonHandler() : pImpl(new (std::nothrow) impl) {}
// Destructor
ButtonHandler::~ButtonHandler() {
    
}


// Private Functions

bool CUI::initVars() {
    if (!rnd) {
        SDL_Log("Renderer is null [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    if (!evn) {
        SDL_Log("Event handler is null [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    if (!font) {
        SDL_Log("Font is null [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    eMouse = &evn->button ;
    
    return true ;
}

bool CUI::initText() {
    return true ;
}


// Constructor

CUI::CreditsUI() {}

// Destructor

CUI::~CreditsUI() {}


// Setters

CUI &CUI::setRenderer(SDL_Renderer *rnd) noexcept {
    if (!rnd) {
        SDL_Log("Provided renderer is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->rnd = rnd ;
    return *this ;
}

CUI &CUI::setEventHandler(SDL_Event *evn) noexcept {
    if (!evn) {
        SDL_Log("Provided event handler is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->evn = evn ;
    return *this ;
}

CUI &CUI::exitReset() noexcept {
    bExitRequest = false ;
    return *this ;
}

CUI &CUI::setWindowSize(WindowSize size) noexcept {
    wndSize = size ;
    return *this ;
}


// font

CUI &CUI::setFont(TTF_Font *font) noexcept {
    if (!font) {
        SDL_Log("Provided font is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->font = font ;
    return *this ;
}

CUI &CUI::setFontSize(const int size) noexcept {
    if (size <= 0) {
        SDL_Log("Font size can't be lower than 1 [%s]\n", __FUNCTION__) ;
        nFontSize = 20 ;
        return *this ;
    }
    
    nFontSize = size ;
    return *this ;
}


// Text

CUI &CUI::setprojectCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    projectCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setsfxCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    sfxCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setmusicCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    musicCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setbackgroundCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    backgroundCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setcharacterKnightCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    characterKnightCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setcharacterEnemyCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    characterEnemyCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setfontArimoCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    fontArimoCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setfontKaushanCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    fontKaushanCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setlogoCreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    logoCredits.pImpl->text = text ;
    return *this ;
}

CUI &CUI::setUICreditsText(std::string text) {
    if (text.empty()) {
        SDL_Log("Provided text is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    UICredits.pImpl->text = text ;
    return *this ;
}


// Getters

bool CUI::exitRequested() const noexcept {
    return bExitRequest ;
}

// Functions

bool CUI::init() {
    if (!initVars()) {
        bInitFailed = true ;
        return false ;
    }
    
    if (!initText()) {
        return false ;
    }
    
    initSize() ;
    
    return true ;
}

void CUI::update() {
    if (bInitFailed) [[unlikely]] {
        return ;
    }
    
    // TODO: Add Button Event
    switch(evn->type) {
        
        case SDL_EVENT_MOUSE_MOTION: {
            break ;
        }
        
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            break ;
        }
        
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            break ;
        }
        
        default: {
            break ;
        }
    }
}

void CUI::render() {
    if (bInitFailed) [[unlikely]] {
        return ;
    }
    
    if (!projectCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, projectCredits.pImpl->texture, nullptr, &projectCredits.pImpl->rect) ;
    }
    
    if (!sfxCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, sfxCredits.pImpl->texture, nullptr, &sfxCredits.pImpl->rect) ;
    }
    
    if (!musicCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, musicCredits.pImpl->texture, nullptr, &musicCredits.pImpl->rect) ;
    }
    
    if (!backgroundCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, backgroundCredits.pImpl->texture, nullptr, &backgroundCredits.pImpl->rect) ;
    }
    
    if (!characterKnightCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, characterKnightCredits.pImpl->texture, nullptr, &characterKnightCredits.pImpl->rect) ;
    }
    
    if (!characterEnemyCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, characterEnemyCredits.pImpl->texture, nullptr, &characterEnemyCredits.pImpl->rect) ;
    }
    
    if (!fontArimoCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, fontArimoCredits.pImpl->texture, nullptr, &fontArimoCredits.pImpl->rect) ;
    }
    
    if (!fontKaushanCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, fontKaushanCredits.pImpl->texture, nullptr, &fontKaushanCredits.pImpl->rect) ;
    }
    
    if (!logoCredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, logoCredits.pImpl->texture, nullptr, &logoCredits.pImpl->rect) ;
    }
    
    if (!UICredits.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, UICredits.pImpl->texture, nullptr, &UICredits.pImpl->rect) ;
    }
}