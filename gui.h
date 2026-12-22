#ifndef GUI_H
#define GUI_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>
#include "blockchain.h"

using namespace std;

// Forward declarations
class Button;
class InputField;
class Panel;

enum class AppState {
    MAIN_MENU,
    ADD_TRANSACTION,
    MINE_BLOCK,
    VIEW_BLOCKCHAIN,
    VIEW_TRANSACTIONS,
    CHECK_BALANCE,
    STATISTICS,
    SETTINGS
};

class BlockchainGUI {
private:
    sf::RenderWindow window;
    sf::Font font;
    Blockchain* blockchain;
    AppState currentState;
    
    // UI Colors
    sf::Color primaryColor;
    sf::Color secondaryColor;
    sf::Color accentColor;
    sf::Color backgroundColor;
    sf::Color textColor;
    sf::Color successColor;
    sf::Color errorColor;
    
    // UI Elements
    vector<unique_ptr<Button>> buttons;
    vector<unique_ptr<InputField>> inputFields;
    unique_ptr<Panel> mainPanel;
    
    // Input handling
    string activeInput;
    string fromAddress, toAddress, amountStr, checkAddress;
    string difficultyStr, rewardStr;  // New settings inputs
    
    // Animation and feedback
    float animationTime;
    string statusMessage;
    sf::Color statusColor;
    float statusTimer;
    
    // Scrolling for blockchain view
    float scrollOffset;
    
    void initializeColors();
    void initializeUI();
    void handleEvents();
    void update(float deltaTime);
    void render();
    
    // State-specific rendering
    void renderMainMenu();
    void renderAddTransaction();
    void renderMineBlock();
    void renderBlockchain();
    void renderTransactions();
    void renderCheckBalance();
    void renderStatistics();
    void renderSettings();
    
    // UI Helper functions
    void drawButton(const sf::Vector2f& position, const sf::Vector2f& size, 
                   const string& text, bool isHovered = false, bool isPressed = false);
    void drawInputField(const sf::Vector2f& position, const sf::Vector2f& size,
                       const string& label, const string& value, bool isActive = false);
    void drawPanel(const sf::Vector2f& position, const sf::Vector2f& size);
    void drawText(const string& text, const sf::Vector2f& position, 
                 int fontSize = 20, sf::Color color = sf::Color::White, bool centered = false);
    void drawBlock(const Block& block, const sf::Vector2f& position, float width);
    void drawTransaction(const Transaction& tx, const sf::Vector2f& position, float width);
    
    // Input handling
    void handleTextInput(sf::Uint32 unicode);
    void clearInputFields();
    void setStatusMessage(const string& message, bool isError = false);
    
    // Navigation
    void setState(AppState newState);
    
public:
    BlockchainGUI(Blockchain* bc);
    ~BlockchainGUI();
    
    bool isOpen() const;
    void run();
};

// UI Component Classes
class Button {
private:
    sf::Vector2f position;
    sf::Vector2f size;
    string text;
    bool isHovered;
    bool isPressed;
    
public:
    Button(const sf::Vector2f& pos, const sf::Vector2f& sz, const string& txt);
    
    bool contains(const sf::Vector2f& point) const;
    void setHovered(bool hovered);
    void setPressed(bool pressed);
    
    sf::Vector2f getPosition() const { return position; }
    sf::Vector2f getSize() const { return size; }
    string getText() const { return text; }
    bool getIsHovered() const { return isHovered; }
    bool getIsPressed() const { return isPressed; }
};

class InputField {
private:
    sf::Vector2f position;
    sf::Vector2f size;
    string label;
    string value;
    bool isActive;
    int maxLength;
    
public:
    InputField(const sf::Vector2f& pos, const sf::Vector2f& sz, const string& lbl, int maxLen = 50);
    
    bool contains(const sf::Vector2f& point) const;
    void setActive(bool active);
    void addCharacter(char c);
    void removeCharacter();
    void clear();
    
    sf::Vector2f getPosition() const { return position; }
    sf::Vector2f getSize() const { return size; }
    string getLabel() const { return label; }
    string getValue() const { return value; }
    bool getIsActive() const { return isActive; }
    void setValue(const string& val) { value = val; }
};

class Panel {
private:
    sf::Vector2f position;
    sf::Vector2f size;
    sf::Color backgroundColor;
    sf::Color borderColor;
    float borderThickness;
    
public:
    Panel(const sf::Vector2f& pos, const sf::Vector2f& sz, sf::Color bgColor = sf::Color(50, 50, 50, 200));
    
    void draw(sf::RenderWindow& window);
    
    sf::Vector2f getPosition() const { return position; }
    sf::Vector2f getSize() const { return size; }
};

#endif
