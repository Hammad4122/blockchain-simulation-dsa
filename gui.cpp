#include "gui.h"
#include "logger.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <math.h>

// Constructor
BlockchainGUI::BlockchainGUI(Blockchain* bc) : blockchain(bc), currentState(AppState::MAIN_MENU),
                                               animationTime(0), scrollOffset(0), statusTimer(0) {
    // Create window with minimize, maximize, and close buttons
    window.create(sf::VideoMode(1200, 800), "AlgoChain - Blockchain Simulation", 
                  sf::Style::Titlebar | sf::Style::Close | sf::Style::Resize);
    window.setFramerateLimit(60);
    
    // Load font
    if (!font.loadFromFile("arial.ttf")) {
        // Try loading system font or use default
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            Logger::warning("Could not load font. Text may not display correctly.", "GUI");
        } else {
            Logger::debug("Font loaded from system directory", "GUI");
        }
    } else {
        Logger::debug("Font loaded successfully from local directory", "GUI");
    }
    
    initializeColors();
    initializeUI();
}

BlockchainGUI::~BlockchainGUI() {
    // Clean up
}

void BlockchainGUI::initializeColors() {
    // Vibrant Purple/Green palette
    primaryColor = sf::Color(103, 58, 183);      // Deep Purple
    secondaryColor = sf::Color(255, 193, 7);     // Amber
    accentColor = sf::Color(0, 188, 212);        // Cyan
    backgroundColor = sf::Color(33, 33, 33);      // Almost Black
    textColor = sf::Color(255, 255, 255);        // Pure White
    successColor = sf::Color(76, 175, 80);       // Green
    errorColor = sf::Color(255, 87, 34);         // Deep Orange
}

void BlockchainGUI::initializeUI() {
    // Clear existing UI elements
    buttons.clear();
    inputFields.clear();
    
    // Initialize based on current state
    switch (currentState) {
        case AppState::MAIN_MENU:
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 200), sf::Vector2f(300, 60), "Add Transaction"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 280), sf::Vector2f(300, 60), "Mine Block"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 360), sf::Vector2f(300, 60), "View Blockchain"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 440), sf::Vector2f(300, 60), "Transaction Pool"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 520), sf::Vector2f(300, 60), "Check Balance"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 600), sf::Vector2f(300, 60), "Statistics"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 700), sf::Vector2f(120, 50), "Settings"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(620, 700), sf::Vector2f(120, 50), "Exit"));
            break;
            
        case AppState::ADD_TRANSACTION:
            inputFields.push_back(make_unique<InputField>(sf::Vector2f(350, 250), sf::Vector2f(300, 40), "From Address:"));
            inputFields.push_back(make_unique<InputField>(sf::Vector2f(350, 320), sf::Vector2f(300, 40), "To Address:"));
            inputFields.push_back(make_unique<InputField>(sf::Vector2f(350, 390), sf::Vector2f(300, 40), "Amount:"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(400, 480), sf::Vector2f(200, 50), "Add Transaction"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 700), sf::Vector2f(150, 50), "Back"));
            break;
            
        case AppState::MINE_BLOCK:
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 400), sf::Vector2f(200, 50), "Mine Block"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 700), sf::Vector2f(150, 50), "Back"));
            break;
            
        case AppState::VIEW_BLOCKCHAIN:
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 700), sf::Vector2f(150, 50), "Back"));
            break;
            
        case AppState::VIEW_TRANSACTIONS:
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 700), sf::Vector2f(150, 50), "Back"));
            break;
            
        case AppState::STATISTICS:
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 700), sf::Vector2f(150, 50), "Back"));
            break;
            
        case AppState::CHECK_BALANCE:
            inputFields.push_back(make_unique<InputField>(sf::Vector2f(350, 300), sf::Vector2f(300, 40), "Address:"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 380), sf::Vector2f(150, 50), "Check"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 700), sf::Vector2f(150, 50), "Back"));
            break;
            
        case AppState::SETTINGS:
            inputFields.push_back(make_unique<InputField>(sf::Vector2f(350, 250), sf::Vector2f(300, 40), "Difficulty (1-6):"));
            inputFields.push_back(make_unique<InputField>(sf::Vector2f(350, 320), sf::Vector2f(300, 40), "Mining Reward:"));
            // Set current values
            inputFields[0]->setValue(to_string(blockchain->getDifficulty()));
            inputFields[1]->setValue(to_string(blockchain->getMiningReward()));
            buttons.push_back(make_unique<Button>(sf::Vector2f(400, 420), sf::Vector2f(200, 50), "Apply Settings"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(450, 500), sf::Vector2f(100, 40), "Reset"));
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 700), sf::Vector2f(150, 50), "Back"));
            break;
            
        default:
            buttons.push_back(make_unique<Button>(sf::Vector2f(50, 50), sf::Vector2f(100, 40), "Back"));
            break;
    }
}

bool BlockchainGUI::isOpen() const {
    return window.isOpen();
}

void BlockchainGUI::run() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        
        handleEvents();
        update(deltaTime);
        render();
    }
}

void BlockchainGUI::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        switch (event.type) {
            case sf::Event::Closed:
                window.close();
                break;
                
            case sf::Event::MouseButtonPressed:
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
                    Logger::debug("Mouse click detected at position (" + std::to_string(mousePos.x) + ", " + std::to_string(mousePos.y) + ")", "GUI");
                    
                    // Debug: Show all buttons and their positions (only in debug mode)
                    std::stringstream buttonInfo;
                    buttonInfo << "Available buttons in state " << static_cast<int>(currentState) << ":";
                    Logger::debug(buttonInfo.str(), "GUI");
                    
                    for (size_t i = 0; i < buttons.size(); i++) {
                        auto& button = buttons[i];
                        sf::Vector2f pos = button->getPosition();
                        sf::Vector2f size = button->getSize();
                        std::stringstream ss;
                        ss << "Button " << i << ": '" << button->getText() << "' at (" 
                           << pos.x << ", " << pos.y << ") size (" << size.x << ", " << size.y << ")";
                        ss << " - Contains mouse: " << (button->contains(mousePos) ? "YES" : "NO");
                        Logger::debug(ss.str(), "GUI");
                    }
                    
                    // Check button clicks
                    bool buttonClicked = false;
                    for (auto& button : buttons) {
                        if (button->contains(mousePos)) {
                            button->setPressed(true);
                            buttonClicked = true;
                            
                            // Handle button actions
                            string buttonText = button->getText();
                            Logger::info("Button clicked: '" + buttonText + "' in state: " + std::to_string(static_cast<int>(currentState)), "GUI");
                            
                            if (buttonText == "Back" || buttonText == "← Back") {
                                Logger::info("Navigating back to main menu", "GUI");
                                setState(AppState::MAIN_MENU);
                                break;
                            } else if (buttonText == "Add Transaction" && currentState == AppState::MAIN_MENU) {
                                setState(AppState::ADD_TRANSACTION);
                                break;
                            } else if (buttonText == "Mine Block" && currentState == AppState::MAIN_MENU) {
                                setState(AppState::MINE_BLOCK);
                                break;
                            } else if (buttonText == "Mine Block" && currentState == AppState::MINE_BLOCK) {
                                // Perform mining
                                blockchain->mineBlock();
                                setStatusMessage("Block mined successfully!", false);
                                break;
                            } else if (buttonText == "View Blockchain") {
                                setState(AppState::VIEW_BLOCKCHAIN);
                                break;
                            } else if (buttonText == "Transaction Pool") {
                                setState(AppState::VIEW_TRANSACTIONS);
                                break;
                            } else if (buttonText == "Check Balance" && currentState == AppState::MAIN_MENU) {
                                setState(AppState::CHECK_BALANCE);
                                break;
                            } else if (buttonText == "Statistics") {
                                setState(AppState::STATISTICS);
                                break;
                            } else if (buttonText == "Settings") {
                                setState(AppState::SETTINGS);
                                break;
                            } else if (buttonText == "Exit") {
                                window.close();
                                break;
                            } else if (buttonText == "Add Transaction" && currentState == AppState::ADD_TRANSACTION) {
                                // Process transaction
                                if (inputFields.size() >= 3) {
                                    string from = inputFields[0]->getValue();
                                    string to = inputFields[1]->getValue();
                                    string amountStr = inputFields[2]->getValue();
                                    
                                    if (!from.empty() && !to.empty() && !amountStr.empty()) {
                                        try {
                                            double amount = stod(amountStr);
                                            Transaction tx(from, to, amount);
                                            blockchain->addTransaction(tx);
                                            setStatusMessage("Transaction added successfully!", false);
                                            clearInputFields();
                                        } catch (const exception& e) {
                                            setStatusMessage("Invalid amount!", true);
                                        }
                                    } else {
                                        setStatusMessage("Please fill all fields!", true);
                                    }
                                }
                                break;
                            } else if (buttonText == "Check" && currentState == AppState::CHECK_BALANCE) {
                                if (!inputFields.empty()) {
                                    string address = inputFields[0]->getValue();
                                    if (!address.empty()) {
                                        double balance = blockchain->getBalance(address);
                                        setStatusMessage("Balance: " + to_string(balance), false);
                                    } else {
                                        setStatusMessage("Please enter an address!", true);
                                    }
                                }
                                break;
                            } else if (buttonText == "Mine Block" && currentState == AppState::MINE_BLOCK) {
                                // Start mining process
                                try {
                                    // Check if there are transactions to mine
                                    if (blockchain->getTransactionPool().empty()) {
                                        setStatusMessage("No transactions to mine! Add some transactions first.", true);
                                        break;
                                    }
                                    
                                    setStatusMessage("Mining block... Please wait.", false);
                                    
                                    sf::Clock miningClock;
                                    miningClock.restart();
                                    
                                    blockchain->mineBlock();
                                    float miningTime = miningClock.getElapsedTime().asMilliseconds();
                                    setStatusMessage("Block mined successfully in " + to_string((int)miningTime) + "ms! Click Back to return.", false);
                                    
                                } catch (const exception& e) {
                                    setStatusMessage("Mining failed: " + string(e.what()), true);
                                }
                                break;
                            } else if (buttonText == "Apply Settings" && currentState == AppState::SETTINGS) {
                                // Apply difficulty and reward settings
                                if (inputFields.size() >= 2) {
                                    string diffStr = inputFields[0]->getValue();
                                    string rewardStr = inputFields[1]->getValue();
                                    
                                    try {
                                        if (!diffStr.empty()) {
                                            int newDifficulty = stoi(diffStr);
                                            blockchain->setDifficulty(newDifficulty);
                                        }
                                        if (!rewardStr.empty()) {
                                            double newReward = stod(rewardStr);
                                            blockchain->setMiningReward(newReward);
                                        }
                                        setStatusMessage("Settings applied successfully!", false);
                                        clearInputFields();
                                    } catch (const exception& e) {
                                        setStatusMessage("Invalid values! Use numbers only.", true);
                                    }
                                }
                                break;
                            } else if (buttonText == "Reset" && currentState == AppState::SETTINGS) {
                                // Reset to default values
                                blockchain->setDifficulty(1);
                                blockchain->setMiningReward(10.0);
                                // Update input fields to show new values
                                if (inputFields.size() >= 2) {
                                    inputFields[0]->setValue(to_string(blockchain->getDifficulty()));
                                    inputFields[1]->setValue(to_string(blockchain->getMiningReward()));
                                }
                                setStatusMessage("Settings reset to defaults!", false);
                                break;
                            }
                            break; // Exit the button loop after handling one button
                        }
                    }
                    
                    // Only check input field clicks if no button was clicked
                    if (!buttonClicked) {
                        for (auto& field : inputFields) {
                            field->setActive(field->contains(mousePos));
                        }
                    }
                }
                break;
                
            case sf::Event::MouseButtonReleased:
                if (event.mouseButton.button == sf::Mouse::Left) {
                    for (auto& button : buttons) {
                        button->setPressed(false);
                    }
                }
                break;
                
            case sf::Event::MouseMoved:
                {
                    sf::Vector2f mousePos(static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y));
                    for (auto& button : buttons) {
                        button->setHovered(button->contains(mousePos));
                    }
                }
                break;
                
            case sf::Event::TextEntered:
                handleTextInput(event.text.unicode);
                break;
                
            case sf::Event::KeyPressed:
                if (event.key.code == sf::Keyboard::Return) {
                    // Handle enter key for quick actions
                } else if (event.key.code == sf::Keyboard::Escape) {
                    if (currentState != AppState::MAIN_MENU) {
                        setState(AppState::MAIN_MENU);
                    }
                } else if (event.key.code == sf::Keyboard::Backspace) {
                    for (auto& field : inputFields) {
                        if (field->getIsActive()) {
                            field->removeCharacter();
                        }
                    }
                }
                break;
                
            case sf::Event::MouseWheelScrolled:
                if (currentState == AppState::VIEW_BLOCKCHAIN) {
                    scrollOffset += event.mouseWheelScroll.delta * 20;
                    scrollOffset = max(0.0f, scrollOffset);
                }
                break;
        }
    }
}

void BlockchainGUI::handleTextInput(sf::Uint32 unicode) {
    if (unicode >= 32 && unicode < 127) { // Printable ASCII characters
        for (auto& field : inputFields) {
            if (field->getIsActive()) {
                field->addCharacter(static_cast<char>(unicode));
                break;
            }
        }
    }
}

void BlockchainGUI::update(float deltaTime) {
    animationTime += deltaTime;
    
    // Update status message timer
    if (statusTimer > 0) {
        statusTimer -= deltaTime;
        if (statusTimer <= 0) {
            statusMessage.clear();
        }
    }
    
    // Handle mining block state - removed auto-mining logic
    // Mining is now handled by button click
}

void BlockchainGUI::render() {
    window.clear(backgroundColor);
    
    // Render based on current state
    switch (currentState) {
        case AppState::MAIN_MENU:
            renderMainMenu();
            break;
        case AppState::ADD_TRANSACTION:
            renderAddTransaction();
            break;
        case AppState::MINE_BLOCK:
            renderMineBlock();
            break;
        case AppState::VIEW_BLOCKCHAIN:
            renderBlockchain();
            break;
        case AppState::VIEW_TRANSACTIONS:
            renderTransactions();
            break;
        case AppState::CHECK_BALANCE:
            renderCheckBalance();
            break;
        case AppState::STATISTICS:
            renderStatistics();
            break;
        case AppState::SETTINGS:
            renderSettings();
            break;
    }
    
    // Render status message
    if (!statusMessage.empty() && statusTimer > 0) {
        drawText(statusMessage, sf::Vector2f(600, 750), 18, statusColor, true);
    }
    
    window.display();
}

void BlockchainGUI::renderMainMenu() {
    // Title
    drawText("AlgoChain", sf::Vector2f(600, 50), 48, primaryColor, true);
    drawText("Blockchain Simulation", sf::Vector2f(600, 110), 24, textColor, true);
    
    // Stats overview
    string stats = "Blocks: " + to_string(blockchain->getChainLength()) + 
                  " | Difficulty: " + to_string(blockchain->getDifficulty());
    drawText(stats, sf::Vector2f(600, 150), 16, textColor, true);
    
    // Render buttons
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
}

void BlockchainGUI::renderAddTransaction() {
    drawText("Add New Transaction", sf::Vector2f(600, 100), 36, primaryColor, true);
    
    // Render input fields
    for (auto& field : inputFields) {
        drawInputField(field->getPosition(), field->getSize(), field->getLabel(), 
                      field->getValue(), field->getIsActive());
    }
    
    // Render buttons
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
}

void BlockchainGUI::renderMineBlock() {
    drawText("Mine New Block", sf::Vector2f(600, 150), 36, primaryColor, true);
    
    // Show pending transactions count
    int pendingCount = blockchain->getTransactionPool().size();
    string pendingText = "Pending transactions: " + to_string(pendingCount);
    drawText(pendingText, sf::Vector2f(600, 220), 20, textColor, true);
    
    if (pendingCount == 0) {
        drawText("Add some transactions before mining!", sf::Vector2f(600, 250), 18, errorColor, true);
    } else {
        drawText("Ready to mine a new block.", sf::Vector2f(600, 250), 18, successColor, true);
    }
    
    // Show current difficulty
    string diffText = "Mining difficulty: " + to_string(blockchain->getDifficulty());
    drawText(diffText, sf::Vector2f(600, 280), 16, textColor, true);
    
    // Render buttons
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
    
    // Show status message if any
    if (!statusMessage.empty()) {
        drawText(statusMessage, sf::Vector2f(600, 500), 18, statusColor, true);
    }
}

void BlockchainGUI::renderBlockchain() {
    drawText("Blockchain Explorer", sf::Vector2f(600, 30), 36, primaryColor, true);
    
    string chainInfo = "Total Blocks: " + to_string(blockchain->getChainLength()) + 
                      " | Valid: " + (blockchain->isChainValid() ? "Yes" : "No");
    drawText(chainInfo, sf::Vector2f(600, 70), 16, textColor, true);
    
    // Render blockchain
    float yPos = 100 - scrollOffset;
    float blockWidth = 1100;
    float blockHeight = 150;
    
    for (int i = 0; i < blockchain->getChainLength(); i++) {
        if (yPos > -blockHeight && yPos < 800) {
            const Block& block = blockchain->getBlock(i);
            drawBlock(block, sf::Vector2f(50, yPos), blockWidth);
        }
        yPos += blockHeight + 20;
    }
    
    // Scroll instruction
    if (blockchain->getChainLength() > 4) {
        drawText("Use mouse wheel to scroll", sf::Vector2f(600, 750), 14, textColor, true);
    }
    
    // Render back button
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
}

void BlockchainGUI::renderTransactions() {
    drawText("Transaction Pool", sf::Vector2f(600, 50), 36, primaryColor, true);
    
    const vector<Transaction>& txPool = blockchain->getTransactionPool();
    string poolInfo = "Pending Transactions: " + to_string(txPool.size());
    drawText(poolInfo, sf::Vector2f(600, 90), 18, textColor, true);
    
    if (txPool.empty()) {
        drawText("No pending transactions", sf::Vector2f(600, 300), 20, textColor, true);
        drawText("Add some transactions to see them here", sf::Vector2f(600, 330), 16, textColor, true);
    } else {
        float yPos = 150;
        float txWidth = 1100;
        float txHeight = 80;
        
        for (size_t i = 0; i < txPool.size() && i < 8; i++) {
            drawTransaction(txPool[i], sf::Vector2f(50, yPos), txWidth);
            yPos += txHeight + 10;
        }
        
        if (txPool.size() > 8) {
            drawText("... and " + to_string(txPool.size() - 8) + " more", 
                    sf::Vector2f(600, yPos), 16, textColor, true);
        }
    }
    
    // Render back button
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
}

void BlockchainGUI::renderCheckBalance() {
    drawText("Check Balance", sf::Vector2f(600, 100), 36, primaryColor, true);
    
    // Render input fields
    for (auto& field : inputFields) {
        drawInputField(field->getPosition(), field->getSize(), field->getLabel(), 
                      field->getValue(), field->getIsActive());
    }
    
    // Render buttons
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
}

void BlockchainGUI::renderStatistics() {
    drawText("Blockchain Statistics", sf::Vector2f(600, 100), 36, primaryColor, true);
    
    float yPos = 200;
    string stats[] = {
        "Total Blocks: " + to_string(blockchain->getChainLength()),
        "Mining Difficulty: " + to_string(blockchain->getDifficulty()),
        "Mining Reward: " + to_string(blockchain->getMiningReward()),
        "Chain Valid: " + string(blockchain->isChainValid() ? "Yes" : "No")
    };
    
    for (const string& stat : stats) {
        drawText(stat, sf::Vector2f(100, yPos), 20, textColor);
        yPos += 40;
    }
    
    // Render back button
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
}

void BlockchainGUI::renderSettings() {
    drawText("Blockchain Settings", sf::Vector2f(600, 100), 36, primaryColor, true);
    
    // Show current settings
    float yPos = 180;
    stringstream rewardStream;
    rewardStream << fixed << setprecision(1) << blockchain->getMiningReward();
    string currentSettings[] = {
        "Current Difficulty: " + to_string(blockchain->getDifficulty()) + " (1-6 range)",
        "Current Mining Reward: " + rewardStream.str() + " coins"
    };
    
    for (const string& setting : currentSettings) {
        drawText(setting, sf::Vector2f(100, yPos), 18, textColor);
        yPos += 30;
    }
    
    // Render input fields
    for (auto& field : inputFields) {
        drawInputField(field->getPosition(), field->getSize(), field->getLabel(), 
                      field->getValue(), field->getIsActive());
    }
    
    // Instructions
    drawText("Enter new values and click 'Apply Settings'", sf::Vector2f(600, 380), 16, textColor, true);
    drawText("Higher difficulty = more secure but slower mining", sf::Vector2f(600, 560), 14, textColor, true);
    drawText("Difficulty 1-2: Fast | 3-4: Moderate | 5-6: Slow", sf::Vector2f(600, 580), 14, textColor, true);
    
    // Render buttons
    for (auto& button : buttons) {
        drawButton(button->getPosition(), button->getSize(), button->getText(), 
                  button->getIsHovered(), button->getIsPressed());
    }
}

// UI Helper Functions
void BlockchainGUI::drawButton(const sf::Vector2f& position, const sf::Vector2f& size, 
                              const string& text, bool isHovered, bool isPressed) {
    sf::RectangleShape button(size);
    button.setPosition(position);
    
    if (isPressed) {
        button.setFillColor(sf::Color(primaryColor.r * 0.8f, primaryColor.g * 0.8f, primaryColor.b * 0.8f));
    } else if (isHovered) {
        button.setFillColor(sf::Color(primaryColor.r * 1.1f, primaryColor.g * 1.1f, primaryColor.b * 1.1f));
    } else {
        button.setFillColor(primaryColor);
    }
    
    button.setOutlineThickness(2);
    button.setOutlineColor(secondaryColor);
    
    window.draw(button);
    
    // Draw text
    sf::Text buttonText(text, font, 20);
    buttonText.setFillColor(textColor);
    sf::FloatRect textBounds = buttonText.getLocalBounds();
    buttonText.setPosition(
        position.x + (size.x - textBounds.width) / 2,
        position.y + (size.y - textBounds.height) / 2 - 5
    );
    window.draw(buttonText);
}

void BlockchainGUI::drawInputField(const sf::Vector2f& position, const sf::Vector2f& size,
                                  const string& label, const string& value, bool isActive) {
    // Draw label
    drawText(label, sf::Vector2f(position.x, position.y - 25), 16, textColor);
    
    // Draw input box
    sf::RectangleShape inputBox(size);
    inputBox.setPosition(position);
    inputBox.setFillColor(sf::Color(60, 60, 60));
    inputBox.setOutlineThickness(2);
    inputBox.setOutlineColor(isActive ? primaryColor : secondaryColor);
    window.draw(inputBox);
    
    // Draw text
    sf::Text inputText(value, font, 16);
    inputText.setFillColor(textColor);
    inputText.setPosition(position.x + 10, position.y + 10);
    window.draw(inputText);
    
    // Draw cursor if active
    if (isActive) {
        float cursorX = position.x + 10 + inputText.getLocalBounds().width;
        sf::RectangleShape cursor(sf::Vector2f(2, size.y - 10));
        cursor.setPosition(cursorX, position.y + 5);
        cursor.setFillColor(textColor);
        if (fmod(animationTime, 1.0f) < 0.5f) {
            window.draw(cursor);
        }
    }
}

void BlockchainGUI::drawPanel(const sf::Vector2f& position, const sf::Vector2f& size) {
    sf::RectangleShape panel(size);
    panel.setPosition(position);
    panel.setFillColor(sf::Color(50, 50, 50, 200));
    panel.setOutlineThickness(1);
    panel.setOutlineColor(secondaryColor);
    window.draw(panel);
}

void BlockchainGUI::drawText(const string& text, const sf::Vector2f& position, 
                            int fontSize, sf::Color color, bool centered) {
    sf::Text sfText(text, font, fontSize);
    sfText.setFillColor(color);
    
    if (centered) {
        sf::FloatRect textBounds = sfText.getLocalBounds();
        sfText.setPosition(position.x - textBounds.width / 2, position.y);
    } else {
        sfText.setPosition(position);
    }
    
    window.draw(sfText);
}

void BlockchainGUI::clearInputFields() {
    for (auto& field : inputFields) {
        field->clear();
    }
}

void BlockchainGUI::setStatusMessage(const string& message, bool isError) {
    statusMessage = message;
    statusColor = isError ? errorColor : successColor;
    statusTimer = 3.0f; // Show for 3 seconds
}

void BlockchainGUI::setState(AppState newState) {
    currentState = newState;
    scrollOffset = 0;
    initializeUI();
}

// Button Implementation
Button::Button(const sf::Vector2f& pos, const sf::Vector2f& sz, const string& txt)
    : position(pos), size(sz), text(txt), isHovered(false), isPressed(false) {
}

bool Button::contains(const sf::Vector2f& point) const {
    return point.x >= position.x && point.x <= position.x + size.x &&
           point.y >= position.y && point.y <= position.y + size.y;
}

void Button::setHovered(bool hovered) {
    isHovered = hovered;
}

void Button::setPressed(bool pressed) {
    isPressed = pressed;
}

// InputField Implementation
InputField::InputField(const sf::Vector2f& pos, const sf::Vector2f& sz, const string& lbl, int maxLen)
    : position(pos), size(sz), label(lbl), isActive(false), maxLength(maxLen) {
}

bool InputField::contains(const sf::Vector2f& point) const {
    return point.x >= position.x && point.x <= position.x + size.x &&
           point.y >= position.y && point.y <= position.y + size.y;
}

void InputField::setActive(bool active) {
    isActive = active;
}

void InputField::addCharacter(char c) {
    if (value.length() < maxLength) {
        value += c;
    }
}

void InputField::removeCharacter() {
    if (!value.empty()) {
        value.pop_back();
    }
}

void InputField::clear() {
    value.clear();
}

// Panel Implementation
Panel::Panel(const sf::Vector2f& pos, const sf::Vector2f& sz, sf::Color bgColor)
    : position(pos), size(sz), backgroundColor(bgColor), borderColor(sf::Color::White), borderThickness(1) {
}

void Panel::draw(sf::RenderWindow& window) {
    sf::RectangleShape panel(size);
    panel.setPosition(position);
    panel.setFillColor(backgroundColor);
    panel.setOutlineThickness(borderThickness);
    panel.setOutlineColor(borderColor);
    window.draw(panel);
}

void BlockchainGUI::drawBlock(const Block& block, const sf::Vector2f& position, float width) {
    float height = 140;
    
    // Main block panel
    drawPanel(position, sf::Vector2f(width, height));
    
    // Block header
    int blockIndex = 0; // We'd need to get this from blockchain
    for (int i = 0; i < blockchain->getChainLength(); i++) {
        if (&blockchain->getBlock(i) == &block) {
            blockIndex = i;
            break;
        }
    }
    
    string blockTitle = (blockIndex == 0) ? "Genesis Block" : "Block #" + to_string(blockIndex);
    drawText(blockTitle, sf::Vector2f(position.x + 20, position.y + 10), 22, 
            (blockIndex == 0) ? successColor : primaryColor);
    
    // Block info
    float leftCol = position.x + 20;
    float rightCol = position.x + width/2 + 20;
    float yOffset = position.y + 40;
    
    // You'd need to add getter methods to Block class for this to work
    drawText("Hash: " + string("0x") + "...", sf::Vector2f(leftCol, yOffset), 14, textColor);
    drawText("Timestamp: " + string("..."), sf::Vector2f(rightCol, yOffset), 14, textColor);
    
    yOffset += 25;
    drawText("Previous Hash: " + string("0x") + "...", sf::Vector2f(leftCol, yOffset), 14, textColor);
    drawText("Nonce: " + string("..."), sf::Vector2f(rightCol, yOffset), 14, textColor);
    
    yOffset += 25;
    drawText("Transactions: " + string("..."), sf::Vector2f(leftCol, yOffset), 14, textColor);
    
    // Block validation indicator
    sf::CircleShape indicator(8);
    indicator.setPosition(position.x + width - 30, position.y + 15);
    indicator.setFillColor(successColor); // Assume valid
    window.draw(indicator);
}

void BlockchainGUI::drawTransaction(const Transaction& tx, const sf::Vector2f& position, float width) {
    float height = 70;
    
    // Transaction panel
    sf::RectangleShape txPanel(sf::Vector2f(width, height));
    txPanel.setPosition(position);
    txPanel.setFillColor(sf::Color(40, 40, 40, 180));
    txPanel.setOutlineThickness(1);
    txPanel.setOutlineColor(sf::Color(100, 100, 100));
    window.draw(txPanel);
    
    // Transaction details
    float leftCol = position.x + 20;
    float rightCol = position.x + width/2 + 20;
    float yPos = position.y + 10;
    
    drawText("From: " + tx.getFromAddress(), sf::Vector2f(leftCol, yPos), 16, textColor);
    drawText("Amount: " + to_string(tx.getAmount()), sf::Vector2f(rightCol, yPos), 16, accentColor);
    
    yPos += 25;
    drawText("To: " + tx.getToAddress(), sf::Vector2f(leftCol, yPos), 16, textColor);
    
    // Transaction hash (first few characters)
    string hashPreview = tx.getHash().substr(0, 16) + "...";
    drawText("Hash: " + hashPreview, sf::Vector2f(rightCol, yPos), 14, sf::Color(150, 150, 150));
}
