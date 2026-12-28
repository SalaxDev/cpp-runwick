#include "CreditsUI.hpp"
#include "CreditsUI.hpp"


using namespace RW ;
using CUI = CreditsUI ;

// Text Handler struct
struct TextHandler::impl {
    SDL_FRect rect = {0, 0, 0, 0} ;
    SDL_Color color = {25, 35, 65, 255} ;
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

TextHandler &TextHandler::centerY() noexcept {
    if (bInitFailed) [[unlikely]] {
        return *this ;
    }
    
    if (!pImpl->texture) {
        SDL_Log("Call loadText(...) before center alignment") ;
        return *this ;
    }
    
    pImpl->rect.y = wSize.y + (wSize.h - pImpl->rect.h) / 2.f ;
    
    return *this ;
}

TextHandler &TextHandler::loadText(TTF_Font *font, SDL_Surface *&surf, SDL_Renderer *&rnd) noexcept {
    if (bInitFailed) [[unlikely]] {
        return *this ;
    }
    
    if (!rnd) {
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
    SDL_Texture *texture = nullptr ;
    TextHandler buttonText ;
    
    bool hovered = false ;
    bool pressed = false ;
    
    // Constructor
    impl() {}
    // Destructor
    ~impl() {}
};

// Constructor
ButtonHandler::ButtonHandler() : pImpl(new (std::nothrow) impl) {
    if (!pImpl) {
        SDL_Log("Failed to create implementation in ButtonHandler [%s]\n", __FUNCTION__) ;
        bInitFailed = true ;
        return ;
    }
}

// Destructor
ButtonHandler::~ButtonHandler() {
    if (pImpl) {
        delete pImpl ;
        pImpl = nullptr ;
    }
}

// Setters

ButtonHandler &ButtonHandler::centerX() noexcept {
    pImpl->rect.x = wSize.x + (wSize.w - pImpl->rect.w) / 2.f ;
    return *this ;
}

ButtonHandler &ButtonHandler::setY(const float y) noexcept {
    pImpl->rect.y = y ;
    return *this ;
}

ButtonHandler &ButtonHandler::setButtonSize(const float width, const float height) noexcept {
    pImpl->rect.w = width ;
    pImpl->rect.h = height ;
    return *this ;
}

ButtonHandler &ButtonHandler::setTexture(SDL_Texture *texture) noexcept {
    pImpl->texture = texture ;
    return *this ;
}

ButtonHandler &ButtonHandler::loadText(TTF_Font *font, SDL_Surface *&surf, SDL_Renderer *&rnd) noexcept {
    if (!font || !rnd) {
        SDL_Log("Can't proceed, provided renderer or font is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    pImpl->buttonText.loadText(font, surf, rnd) ;
    
    
    
    return *this ;
}

// Getters

// Functions
bool ButtonHandler::onMouse(const SDL_MouseButtonEvent *eMouse) const noexcept {
    auto &tar = pImpl->rect ;
    
    if (eMouse->x >= tar.x && // Left side
        eMouse->x <= tar.x + tar.w && // Right side
        eMouse->y >= tar.y && // Upper side
        eMouse->y <= tar.y + tar.h // Lower side
    ) {
        return true ;
    }
    return false ;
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
    projectCredits.wSize = bgRect ;
    projectCredits.loadText(font, surf, rnd) ;
    
    sfxCredits.wSize = bgRect ;
    sfxCredits.loadText(font, surf, rnd) ;
    
    musicCredits.wSize = bgRect ;
    musicCredits.loadText(font, surf, rnd) ;
    
    backgroundCredits.wSize = bgRect ;
    backgroundCredits.loadText(font, surf, rnd) ;
    
    characterKnightCredits.wSize = bgRect ;
    characterKnightCredits.loadText(font, surf, rnd) ;
    
    characterEnemyCredits.wSize = bgRect ;
    characterEnemyCredits.loadText(font, surf, rnd) ;
    
    fontArimoCredits.wSize = bgRect ;
    fontArimoCredits.loadText(font, surf, rnd) ;
    
    fontKaushanCredits.wSize = bgRect ;
    fontKaushanCredits.loadText(font, surf, rnd) ;
    
    logoCredits.wSize = bgRect ;
    logoCredits.loadText(font, surf, rnd) ;
    
    UICredits.wSize = bgRect ;
    UICredits.loadText(font, surf, rnd) ;
    
    
    return true ;
}

bool CUI::initButton() {
    btnBack.wSize = bgRect ;
    
    btnBack.pImpl->buttonText.pImpl->text = "Back" ;
    btnBack.loadText(font, surf, rnd) ;
    btnBack.setTexture(btnBaseTexture) ;
    return true ;
}

void CUI::initSize() {
    // Center Background Alignment
    bgRect.x = wndSize.x + (wndSize.w - bgRect.w) / 2.f ;
    bgRect.y = wndSize.y + (wndSize.h - bgRect.h) / 2.f ;
    
    
    // project Credits
    projectCredits.centerX() ;
    projectCredits.pImpl->rect.y = bgRect.y + nGapSize ;
    
    // sfx Credits
    sfxCredits.centerX() ;
    sfxCredits.pImpl->rect.y = projectCredits.pImpl->rect.y + nGapSize ;
    
    // music Credits
    musicCredits.centerX() ;
    musicCredits.pImpl->rect.y = sfxCredits.pImpl->rect.y + nGapSize ;
    
    // background Credits
    backgroundCredits.centerX() ;
    backgroundCredits.pImpl->rect.y = musicCredits.pImpl->rect.y + nGapSize ;
    
    // character Knight Credits
    characterKnightCredits.centerX() ;
    characterKnightCredits.pImpl->rect.y = backgroundCredits.pImpl->rect.y + nGapSize ;
    
    // character Enemy Credits
    characterEnemyCredits.centerX() ;
    characterEnemyCredits.pImpl->rect.y = characterKnightCredits.pImpl->rect.y + nGapSize ;
    
    // font Arimo Credits
    fontArimoCredits.centerX() ;
    fontArimoCredits.pImpl->rect.y = characterEnemyCredits.pImpl->rect.y + nGapSize ;
    
    // font Kaushan Credits
    fontKaushanCredits.centerX() ;
    fontKaushanCredits.pImpl->rect.y = fontArimoCredits.pImpl->rect.y + nGapSize ;
    
    // logo Credits
    logoCredits.centerX() ;
    logoCredits.pImpl->rect.y = fontKaushanCredits.pImpl->rect.y + nGapSize ;
    
    // UI Credits
    UICredits.centerX() ;
    UICredits.pImpl->rect.y = logoCredits.pImpl->rect.y + nGapSize ;
    
    // Back Button 
    btnBack.setButtonSize(100, 50) ;
    btnBack.setY(bgRect.y + (bgRect.h - btnBack.pImpl->rect.h) - nGapSize) ;
    btnBack.centerX() ;
    
    btnBack.pImpl->buttonText.wSize = btnBack.pImpl->rect ;
    btnBack.pImpl->buttonText.centerX() ;
    btnBack.pImpl->buttonText.centerY() ;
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

CUI &CUI::setBaseTexture(SDL_Texture *texture) noexcept {
    if (!texture) {
        SDL_Log("Provided texture is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnBaseTexture = texture ;
    return *this ;
}

CUI &CUI::setHoverTexture(SDL_Texture *texture) noexcept {
    if (!texture) {
        SDL_Log("Provided texture is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnHoverTexture = texture ;
    return *this ;
}

CUI &CUI::setPressTexture(SDL_Texture *texture) noexcept {
    if (!texture) {
        SDL_Log("Provided texture is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    btnPressTexture = texture ;
    return *this ;
}

CUI &CUI::setBgTexture(SDL_Texture *texture) noexcept {
    bgTexture = texture ;
    return *this ;
}

// Getters
CUI &CUI::setBgSize(int width, int height) noexcept {
    bgRect.w = width ;
    bgRect.h = height ;
    
    return *this ;
}


bool CUI::exitRequest() const noexcept {
    return bExitRequest;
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
    
    if (!initButton()) {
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
            if (btnBack.onMouse(eMouse)) {
                btnBack.pImpl->hovered = true ;
            } else {
                btnBack.pImpl->hovered = false ;
            }
            
            break ;
        }
        
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if (eMouse->button == SDL_BUTTON_LEFT) {
                if (btnBack.onMouse(eMouse)) {
                    btnBack.pImpl->pressed = true ;
                }
            }
            
            break ;
        }
        
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            if (eMouse->button == SDL_BUTTON_LEFT) {
                if (btnBack.pImpl->pressed) {
                    btnBack.pImpl->pressed = false ;
                    if (btnBack.onMouse(eMouse)) {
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
    
    if (btnBack.pImpl->pressed) {
        btnBack.setTexture(btnPressTexture) ;
    } else if (btnBack.pImpl->hovered) {
        btnBack.setTexture(btnHoverTexture) ;
    } else {
        btnBack.setTexture(btnBaseTexture) ;
    }
}

void CUI::render() {
    if (bInitFailed) [[unlikely]] {
        return ;
    }
    
    if (bgTexture) [[likely]] {
        SDL_RenderTexture(rnd, bgTexture, nullptr, &bgRect) ;        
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
    
    if (!btnBack.bInitFailed) [[likely]] {
        SDL_RenderTexture(rnd, btnBack.pImpl->texture, nullptr, &btnBack.pImpl->rect) ;
        SDL_RenderTexture(rnd, btnBack.pImpl->buttonText.pImpl->texture, nullptr, &btnBack.pImpl->buttonText.pImpl->rect) ;
    }
}