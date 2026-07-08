#include "campus/GameApp.hpp"
#include "campus/UI.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <sstream>

namespace campus {
namespace {
constexpr unsigned kWindowWidth = 1280;
constexpr unsigned kWindowHeight = 720;
const sf::Color kBgTop{13, 20, 35};
const sf::Color kBgBottom{24, 39, 58};
const sf::Color kPanel{27, 38, 56, 242};
const sf::Color kPanel2{34, 49, 70};
const sf::Color kText{232, 239, 248};
const sf::Color kMuted{154, 170, 192};
const sf::Color kAccent{73, 169, 255};
const sf::Color kGreen{76, 209, 138};
const sf::Color kGold{246, 193, 82};
const sf::Color kRed{235, 91, 104};

sf::FloatRect navRect(int index) { return {20.f, 102.f + index * 56.f, 180.f, 42.f}; }
sf::FloatRect musicRect() { return {30.f, 655.f, 160.f, 34.f}; }

bool hit(const sf::FloatRect& r, sf::Vector2f p) { return r.contains(p); }

const std::array<sf::Vector2f, 3> kTaskPositions{{{505.f, 350.f}, {790.f, 370.f}, {1085.f, 390.f}}};
const std::array<const char*, 3> kTaskNames{{"Freshman Trial", "Campus Hero", "Final Exam Slayer"}};
const std::array<const char*, 3> kTaskNpcs{{"Senior Student", "Club Leader", "Arena Coach"}};

void drawBackground(sf::RenderTarget& target) {
    sf::VertexArray quad(sf::Quads, 4);
    quad[0] = sf::Vertex({0.f, 0.f}, kBgTop);
    quad[1] = sf::Vertex({static_cast<float>(kWindowWidth), 0.f}, kBgTop);
    quad[2] = sf::Vertex({static_cast<float>(kWindowWidth), static_cast<float>(kWindowHeight)}, kBgBottom);
    quad[3] = sf::Vertex({0.f, static_cast<float>(kWindowHeight)}, kBgBottom);
    target.draw(quad);
}

void drawIconCircle(sf::RenderTarget& target, sf::Vector2f center, float radius, sf::Color fill, sf::Color outline) {
    sf::CircleShape circle(radius);
    circle.setOrigin(radius, radius);
    circle.setPosition(center);
    circle.setFillColor(fill);
    circle.setOutlineColor(outline);
    circle.setOutlineThickness(4.f);
    target.draw(circle);
}

std::string truncate(const std::string& text, std::size_t maxLen) {
    if (text.size() <= maxLen) return text;
    return text.substr(0, maxLen > 3 ? maxLen - 3 : maxLen) + "...";
}
}

void GameApp::AudioManager::load() {
    const std::vector<std::pair<std::string, std::string>> effects{
        {"click", "assets/audio/click.wav"},
        {"hit", "assets/audio/hit.wav"},
        {"heal", "assets/audio/heal.wav"},
        {"victory", "assets/audio/victory.wav"},
        {"defeat", "assets/audio/defeat.wav"}
    };
    for (const auto& [name, path] : effects) {
        sf::SoundBuffer buffer;
        if (buffer.loadFromFile(path)) buffers_.emplace(name, std::move(buffer));
    }
    if (music_.openFromFile("assets/audio/bgm.wav")) {
        music_.setLoop(true);
        music_.setVolume(24.f);
        music_.play();
    }
}

void GameApp::AudioManager::play(const std::string& name) {
    const auto it = buffers_.find(name);
    if (it == buffers_.end()) return;
    effect_.stop();
    effect_.setBuffer(it->second);
    effect_.setVolume(62.f);
    effect_.play();
}

void GameApp::AudioManager::toggleMusic() {
    musicEnabled_ = !musicEnabled_;
    if (musicEnabled_) music_.play();
    else music_.pause();
}

GameApp::GameApp()
    : window_(sf::VideoMode(kWindowWidth, kWindowHeight), "Campus RPG Adventure | C++ Course Design", sf::Style::Titlebar | sf::Style::Close),
      database_("data/campus_rpg.db"),
      autoSave_(std::chrono::seconds(20)) {
    window_.setFramerateLimit(60);
    if (!ui::loadSystemFont(font_, fontPath_)) {
        std::cerr << "Warning: no usable system font found. UI text may not display.\n";
    }
    std::string error;
    if (!database_.open(error)) setToast("Database error: " + error, 6.f);
    audio_.load();
    autoSave_.start();
    timedEvents_.start();
}

GameApp::~GameApp() {
    timedEvents_.stop();
    autoSave_.stop();
}

int GameApp::run() {
    while (window_.isOpen()) {
        sf::Event event{};
        while (window_.pollEvent(event)) processEvent(event);
        update();
        render();
    }
    return 0;
}

void GameApp::processEvent(const sf::Event& event) {
    if (event.type == sf::Event::Closed) {
        if (screen_ != Screen::Menu && screen_ != Screen::Create) saveNow("Exit save");
        window_.close();
        return;
    }
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            if (screen_ == Screen::Menu) window_.close();
            else if (screen_ == Screen::Create) setScreen(Screen::Menu);
            else if (screen_ == Screen::Battle) setToast("Finish or escape the battle first");
            else setScreen(Screen::Map);
        }
        if (screen_ == Screen::Map) {
            if (event.key.code == sf::Keyboard::E) interactMapTask();
            else if (event.key.code == sf::Keyboard::Space) interactMapLocation();
            else if (event.key.code == sf::Keyboard::Num1) { selectedEnemy_ = 0; setToast("Selected: Campus Slime"); }
            else if (event.key.code == sf::Keyboard::Num2) { selectedEnemy_ = 1; setToast("Selected: Lab Robot"); }
            else if (event.key.code == sf::Keyboard::Num3) { selectedEnemy_ = 2; setToast("Selected: Exam Phantom"); }
        }
        if (screen_ == Screen::Create && event.key.code == sf::Keyboard::BackSpace && !nameInput_.empty()) nameInput_.pop_back();
    }
    if (screen_ == Screen::Create && event.type == sf::Event::TextEntered) {
        const sf::Uint32 c = event.text.unicode;
        if (c >= 32 && c < 127 && nameInput_.size() < 18) nameInput_.push_back(static_cast<char>(c));
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        handleClick(window_.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y}));
    }
}

void GameApp::handleClick(sf::Vector2f p) {
    auto click = [&] { audio_.play("click"); };

    if (screen_ == Screen::Menu) {
        if (hit({500.f, 315.f, 280.f, 54.f}, p)) { click(); setScreen(Screen::Create); }
        else if (hit({500.f, 385.f, 280.f, 54.f}, p)) { click(); if (loadSave()) { mapPlayer_ = {625.f, 375.f}; setScreen(Screen::Map); } }
        else if (hit({500.f, 455.f, 280.f, 54.f}, p)) { click(); window_.close(); }
        return;
    }

    if (screen_ == Screen::Create) {
        if (hit({455.f, 455.f, 370.f, 54.f}, p)) {
            click();
            model_.newGame(nameInput_.empty() ? "Player" : nameInput_);
            mapPlayer_ = {625.f, 375.f};
            lastNearTask_ = -1;
            saveNow("New game created");
            setScreen(Screen::Map);
        } else if (hit({455.f, 525.f, 370.f, 46.f}, p)) {
            click();
            setScreen(Screen::Menu);
        }
        return;
    }

    if (screen_ != Screen::Battle) {
        const Screen screens[] = {Screen::Map, Screen::Inventory, Screen::Shop, Screen::Quests, Screen::Analytics, Screen::Network, Screen::Menu};
        for (int i = 0; i < 7; ++i) {
            if (hit(navRect(i), p)) {
                click();
                if (screens[i] == Screen::Menu) saveNow("Manual return to menu");
                setScreen(screens[i]);
                return;
            }
        }
        if (hit(musicRect(), p)) {
            click();
            audio_.toggleMusic();
            setToast(audio_.musicEnabled() ? "Background music on" : "Background music off");
            return;
        }
    }

    switch (screen_) {
        case Screen::Map:
            break;

        case Screen::Inventory: {
            if (hit({1005.f, 88.f, 220.f, 38.f}, p)) { click(); inventorySortByPrice_ = !inventorySortByPrice_; break; }
            const auto items = model_.inventory().view(inventorySortByPrice_);
            for (std::size_t i = 0; i < items.size() && i < 7; ++i) {
                const float y = 145.f + static_cast<float>(i) * 72.f;
                if (hit({1010.f, y + 12.f, 90.f, 36.f}, p)) {
                    click();
                    const auto result = model_.useItem(items[i].id);
                    if (result.success) audio_.play("heal");
                    setToast(result.message);
                    break;
                }
                if (hit({1110.f, y + 12.f, 90.f, 36.f}, p)) {
                    click();
                    std::string msg;
                    model_.deleteItem(items[i].id, msg);
                    setToast(msg);
                    break;
                }
            }
            break;
        }

        case Screen::Shop: {
            const auto& stock = model_.shop().stock();
            for (std::size_t i = 0; i < stock.size(); ++i) {
                const float y = 145.f + static_cast<float>(i) * 72.f;
                if (hit({710.f, y + 12.f, 90.f, 36.f}, p)) {
                    click();
                    std::string msg;
                    model_.buyItem(stock[i].itemId, msg);
                    setToast(msg);
                    break;
                }
            }
            const auto items = model_.inventory().view(true);
            for (std::size_t i = 0; i < items.size() && i < 6; ++i) {
                const float y = 145.f + static_cast<float>(i) * 72.f;
                if (hit({1120.f, y + 12.f, 80.f, 36.f}, p)) {
                    click();
                    std::string msg;
                    model_.sellItem(items[i].id, msg);
                    setToast(msg);
                    break;
                }
            }
            break;
        }

        case Screen::Quests: {
            const auto quests = model_.questRecords();
            for (std::size_t i = 0; i < quests.size(); ++i) {
                const float y = 135.f + static_cast<float>(i) * 125.f;
                if (hit({1050.f, y + 34.f, 150.f, 42.f}, p)) {
                    click();
                    std::string msg;
                    if (quests[i].state == QuestState::Available) model_.acceptQuest(quests[i].id, msg);
                    else if (quests[i].state == QuestState::Completed) model_.claimQuest(quests[i].id, msg);
                    else msg = "No action available for this quest";
                    setToast(msg);
                    break;
                }
            }
            break;
        }

        case Screen::Battle:
            if (!model_.hasActiveBattle()) { setScreen(Screen::Map); break; }
            if (model_.battle()->finished()) {
                if (hit({520.f, 625.f, 240.f, 48.f}, p)) {
                    click();
                    model_.clearBattle();
                    mapPlayer_ = {945.f, 390.f};
                    setScreen(Screen::Map);
                }
                break;
            }
            if (hit({250.f, 615.f, 160.f, 48.f}, p)) { click(); performBattleAction("attack"); }
            else if (hit({430.f, 615.f, 160.f, 48.f}, p)) { click(); performBattleAction("skill"); }
            else if (hit({610.f, 615.f, 160.f, 48.f}, p)) { click(); performBattleAction("guard"); }
            else if (hit({790.f, 615.f, 160.f, 48.f}, p)) { click(); performBattleAction("potion"); }
            else if (hit({970.f, 615.f, 160.f, 48.f}, p)) { click(); performBattleAction("escape"); }
            break;

        case Screen::Analytics:
            if (hit({1010.f, 88.f, 190.f, 38.f}, p)) { click(); refreshAnalytics(); }
            break;

        case Screen::Network:
            if (hit({330.f, 145.f, 230.f, 46.f}, p)) { click(); submitScore(); }
            else if (hit({580.f, 145.f, 230.f, 46.f}, p)) { click(); refreshLeaderboard(); }
            break;

        default: break;
    }
}

int GameApp::nearbyTask() const {
    int best = -1;
    float bestDistance = 52.f;
    for (std::size_t i = 0; i < kTaskPositions.size(); ++i) {
        const sf::Vector2f delta = mapPlayer_ - kTaskPositions[i];
        const float distance = std::sqrt(delta.x * delta.x + delta.y * delta.y);
        if (distance <= bestDistance) {
            bestDistance = distance;
            best = static_cast<int>(i);
        }
    }
    return best;
}

int GameApp::nearbyLocation() const {
    const std::array<sf::Vector2f, 3> entrances{{{390.f, 270.f}, {817.f, 275.f}, {1085.f, 395.f}}};
    for (std::size_t i = 0; i < entrances.size(); ++i) {
        const sf::Vector2f delta = mapPlayer_ - entrances[i];
        if (std::sqrt(delta.x * delta.x + delta.y * delta.y) <= 52.f) return static_cast<int>(i);
    }
    return -1;
}

bool GameApp::mapPositionBlocked(sf::Vector2f position) const {
    if (position.x < 260.f || position.x > 1235.f || position.y < 105.f || position.y > 640.f) return true;
    const sf::FloatRect player{position.x - 11.f, position.y - 24.f, 22.f, 50.f};
    const std::array<sf::FloatRect, 4> blocks{{
        {280.f, 105.f, 220.f, 145.f},
        {705.f, 100.f, 225.f, 155.f},
        {975.f, 405.f, 245.f, 200.f},
        {470.f, 425.f, 255.f, 180.f}
    }};
    for (const auto& block : blocks) if (player.intersects(block)) return true;
    return false;
}

void GameApp::interactMapTask() {
    const int index = nearbyTask();
    if (index < 0) {
        setToast("Move closer to a glowing mission point");
        return;
    }
    const auto quests = model_.questRecords();
    if (index >= static_cast<int>(quests.size())) return;

    std::string message;
    if (quests[index].state == QuestState::Available) {
        model_.acceptQuest(quests[index].id, message);
        saveNow("Mission accepted");
    } else if (quests[index].state == QuestState::Completed) {
        model_.claimQuest(quests[index].id, message);
        saveNow("Mission reward claimed");
    } else if (quests[index].state == QuestState::Accepted) {
        message = quests[index].name + " progress: " + std::to_string(quests[index].progress) + "/" + std::to_string(quests[index].targetCount);
    } else {
        message = "This mission is already completed";
    }
    setToast(message.empty() ? "Mission updated" : message, 4.f);
}

void GameApp::interactMapLocation() {
    const int location = nearbyLocation();
    if (location == 0) {
        model_.restAtDorm();
        audio_.play("heal");
        setToast("Rest completed");
        saveNow("Dormitory save");
    } else if (location == 1) {
        model_.studyAtLibrary();
        setToast("Study session completed");
        saveNow("Library save");
    } else if (location == 2) {
        model_.startBattle(selectedEnemy_);
        setScreen(Screen::Battle);
    } else {
        setToast("Move closer to a building entrance");
    }
}

void GameApp::updateMapMovement(float dt) {
    sf::Vector2f direction{};
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) direction.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) direction.x += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) direction.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) direction.y += 1.f;
    if (direction.x == 0.f && direction.y == 0.f) return;

    if (direction.x < 0.f) mapFacing_ = 0;
    else if (direction.x > 0.f) mapFacing_ = 1;
    else if (direction.y > 0.f) mapFacing_ = 2;
    else mapFacing_ = 3;

    const float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    direction /= length;
    const bool running = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
    const float speed = running ? 300.f : 175.f;
    const sf::Vector2f delta = direction * speed * dt;

    sf::Vector2f next = mapPlayer_;
    const sf::Vector2f tryX{mapPlayer_.x + delta.x, mapPlayer_.y};
    if (!mapPositionBlocked(tryX)) next.x = tryX.x;
    const sf::Vector2f tryY{next.x, mapPlayer_.y + delta.y};
    if (!mapPositionBlocked(tryY)) next.y = tryY.y;
    mapPlayer_ = next;

    const int near = nearbyTask();
    if (near != lastNearTask_) {
        lastNearTask_ = near;
        if (near >= 0) setToast(std::string("Mission point discovered: ") + kTaskNames[near] + " - press E", 4.f);
    }
}

void GameApp::update() {
    const float dt = std::min(frameClock_.restart().asSeconds(), 0.05f);
    if (screen_ == Screen::Map) updateMapMovement(dt);
    if (autoSave_.consumeSaveRequest() && screen_ != Screen::Menu && screen_ != Screen::Create) saveNow("Background auto-save");
    if (screen_ != Screen::Menu && screen_ != Screen::Create && screen_ != Screen::Battle) {
        while (auto event = timedEvents_.tryPopEvent()) {
            model_.applyWorldEvent(*event);
            setToast("Campus event: " + *event, 4.f);
        }
    }
}

void GameApp::render() {
    window_.clear();
    drawBackground(window_);
    const sf::Vector2i mousePixel = sf::Mouse::getPosition(window_);
    const sf::Vector2f mouse = window_.mapPixelToCoords(mousePixel);

    switch (screen_) {
        case Screen::Menu: renderMenu(mouse); break;
        case Screen::Create: renderCreate(mouse); break;
        case Screen::Map: renderMap(mouse); break;
        case Screen::Inventory: renderInventory(mouse); break;
        case Screen::Shop: renderShop(mouse); break;
        case Screen::Quests: renderQuests(mouse); break;
        case Screen::Battle: renderBattle(mouse); break;
        case Screen::Analytics: renderAnalytics(mouse); break;
        case Screen::Network: renderNetwork(mouse); break;
    }
    renderToast();
    window_.display();
}

void GameApp::renderMenu(sf::Vector2f mouse) {
    ui::drawText(window_, font_, "CAMPUS RPG", 62, {422.f, 120.f}, sf::Color(230, 241, 255), true);
    ui::drawText(window_, font_, "Campus Adventure", 26, {520.f, 198.f}, kAccent, true);
    ui::drawText(window_, font_, "Run through the campus, discover mission points and grow stronger.", 17, {360.f, 245.f}, kMuted);
    ui::Button({500.f, 315.f, 280.f, 54.f}, "New Adventure").draw(window_, font_, mouse);
    ui::Button({500.f, 385.f, 280.f, 54.f}, "Continue").draw(window_, font_, mouse);
    ui::Button({500.f, 455.f, 280.f, 54.f}, "Exit").draw(window_, font_, mouse);
    ui::drawText(window_, font_, "WASD / Arrow Keys to move  |  Hold Shift to run  |  E for missions", 15, {365.f, 555.f}, sf::Color(139, 155, 180));
}

void GameApp::renderCreate(sf::Vector2f mouse) {
    ui::drawPanel(window_, {390.f, 150.f, 500.f, 440.f}, sf::Color(24, 36, 53, 245), sf::Color(73, 107, 148), 2.f);
    ui::drawCenteredText(window_, font_, "Create Character", 34, {410.f, 180.f, 460.f, 60.f}, kText, true);
    ui::drawText(window_, font_, "Character name", 18, {455.f, 285.f}, kMuted);
    ui::drawPanel(window_, {455.f, 320.f, 370.f, 62.f}, sf::Color(17, 25, 39), sf::Color(78, 112, 153), 2.f);
    ui::drawText(window_, font_, nameInput_.empty() ? "Type a name..." : nameInput_, 24, {475.f, 335.f}, nameInput_.empty() ? sf::Color(105, 120, 142) : kText, true);
    ui::drawText(window_, font_, "Start with 100 HP, 120 gold, food and medicine.", 15, {455.f, 400.f}, kMuted);
    ui::Button({455.f, 455.f, 370.f, 54.f}, "Start Campus Adventure").draw(window_, font_, mouse);
    ui::Button({455.f, 525.f, 370.f, 46.f}, "Back").draw(window_, font_, mouse);
}

void GameApp::renderSidebar(sf::Vector2f mouse, const std::string& title) {
    ui::drawPanel(window_, {0.f, 68.f, 220.f, 652.f}, sf::Color(18, 27, 41, 245), sf::Color(48, 68, 92), 1.f);
    ui::drawText(window_, font_, title, 21, {20.f, 74.f}, kText, true);
    const std::string labels[] = {"Campus Map", "Backpack", "Shop", "Quests", "Analytics", "Network", "Main Menu"};
    for (int i = 0; i < 7; ++i) ui::Button(navRect(i), labels[i]).draw(window_, font_, mouse);
    ui::drawText(window_, font_, "WASD / Arrows: Move", 14, {28.f, 555.f}, kMuted);
    ui::drawText(window_, font_, "Shift: Run", 14, {28.f, 580.f}, kMuted);
    ui::drawText(window_, font_, "E: Mission  Space: Place", 14, {28.f, 605.f}, kMuted);
    ui::Button(musicRect(), audio_.musicEnabled() ? "Music: ON" : "Music: OFF").draw(window_, font_, mouse);
}

void GameApp::renderTopStatus() {
    ui::drawPanel(window_, {0.f, 0.f, 1280.f, 68.f}, sf::Color(12, 18, 29, 250), sf::Color(48, 66, 89), 1.f);
    ui::drawText(window_, font_, "CAMPUS RPG", 24, {20.f, 18.f}, kText, true);
    const auto& p = model_.player();
    ui::drawText(window_, font_, p.name() + "  Lv." + std::to_string(p.level()), 18, {245.f, 12.f}, kText, true);
    ui::drawBar(window_, {245.f, 37.f, 250.f, 20.f}, static_cast<float>(p.hp()) / p.maxHp(), kRed, font_, "HP " + std::to_string(p.hp()) + "/" + std::to_string(p.maxHp()));
    ui::drawText(window_, font_, "EXP " + std::to_string(p.exp()) + "/" + std::to_string(p.expToNext()), 16, {525.f, 18.f}, kMuted);
    ui::drawText(window_, font_, "Gold " + std::to_string(p.gold()), 18, {750.f, 18.f}, kGold, true);
    ui::drawText(window_, font_, "Wins " + std::to_string(p.wins()), 18, {905.f, 18.f}, kGreen, true);
    ui::drawText(window_, font_, "Score " + std::to_string(p.score()), 18, {1035.f, 18.f}, kAccent, true);
}

void GameApp::renderMap(sf::Vector2f mouse) {
    renderTopStatus();
    renderSidebar(mouse, "Campus Map");

    const sf::FloatRect mapRect{240.f, 85.f, 1020.f, 580.f};
    ui::drawPanel(window_, mapRect, sf::Color(75, 129, 88), sf::Color(104, 158, 115), 1.f);

    sf::RectangleShape road;
    road.setFillColor(sf::Color(199, 190, 164));
    road.setPosition(240.f, 315.f); road.setSize({1020.f, 80.f}); window_.draw(road);
    road.setPosition(580.f, 85.f); road.setSize({90.f, 580.f}); window_.draw(road);
    road.setPosition(895.f, 85.f); road.setSize({65.f, 580.f}); window_.draw(road);

    auto building = [&](sf::FloatRect rect, sf::Color outer, sf::Color inner, const std::string& label) {
        ui::drawPanel(window_, rect, outer, sf::Color(55, 65, 75), 1.f);
        ui::drawPanel(window_, {rect.left + 18.f, rect.top + 18.f, rect.width - 36.f, rect.height - 36.f}, inner, inner, 0.f);
        ui::drawCenteredText(window_, font_, label, 22, rect, sf::Color(245, 245, 245), true);
    };
    building({285.f, 110.f, 210.f, 135.f}, sf::Color(160, 105, 78), sf::Color(210, 151, 108), "Dormitory");
    building({710.f, 105.f, 215.f, 145.f}, sf::Color(82, 122, 164), sf::Color(145, 182, 210), "Library");
    building({980.f, 410.f, 235.f, 190.f}, sf::Color(135, 73, 82), sf::Color(192, 104, 113), "Arena");

    sf::CircleShape lake(95.f);
    lake.setScale(1.25f, 0.82f);
    lake.setPosition(475.f, 430.f);
    lake.setFillColor(sf::Color(71, 153, 197));
    lake.setOutlineColor(sf::Color(140, 210, 235));
    lake.setOutlineThickness(3.f);
    window_.draw(lake);
    ui::drawText(window_, font_, "Campus Lake", 17, {545.f, 505.f}, sf::Color(225, 248, 255), true);

    const auto quests = model_.questRecords();
    for (std::size_t i = 0; i < kTaskPositions.size(); ++i) {
        QuestState state = i < quests.size() ? quests[i].state : QuestState::Available;
        sf::Color color = state == QuestState::Available ? kGold :
                          state == QuestState::Accepted ? kAccent :
                          state == QuestState::Completed ? kGreen : sf::Color(130, 145, 160);
        sf::CircleShape marker(23.f);
        marker.setOrigin(23.f, 23.f);
        marker.setPosition(kTaskPositions[i]);
        marker.setFillColor(sf::Color(40, 65, 58, 230));
        marker.setOutlineColor(color);
        marker.setOutlineThickness(4.f);
        window_.draw(marker);
        const std::string mark = state == QuestState::Available ? "!" : (state == QuestState::Accepted ? "..." : (state == QuestState::Completed ? "?" : "OK"));
        ui::drawCenteredText(window_, font_, mark, 20, {kTaskPositions[i].x - 24.f, kTaskPositions[i].y - 25.f, 48.f, 42.f}, color, true);
        ui::drawCenteredText(window_, font_, kTaskNpcs[i], 12, {kTaskPositions[i].x - 72.f, kTaskPositions[i].y + 28.f, 144.f, 22.f}, kText);
    }

    sf::CircleShape shadow(15.f); shadow.setScale(1.f, 0.45f); shadow.setPosition(mapPlayer_.x - 15.f, mapPlayer_.y + 13.f); shadow.setFillColor(sf::Color(30, 55, 45, 150)); window_.draw(shadow);
    sf::RectangleShape body({22.f, 28.f}); body.setOrigin(11.f, 14.f); body.setPosition(mapPlayer_.x, mapPlayer_.y + 3.f); body.setFillColor(sf::Color(76, 160, 235)); window_.draw(body);
    sf::CircleShape head(11.f); head.setOrigin(11.f, 11.f); head.setPosition(mapPlayer_.x, mapPlayer_.y - 20.f); head.setFillColor(sf::Color(248, 211, 177)); window_.draw(head);

    ui::drawPanel(window_, {255.f, 95.f, 315.f, 62.f}, sf::Color(25, 43, 55, 235), sf::Color(70, 95, 110), 1.f);
    ui::drawText(window_, font_, "WASD / Arrows move  |  Shift runs", 14, {270.f, 105.f}, kText);
    ui::drawText(window_, font_, "E mission  |  Space place  |  1/2/3 enemy", 13, {270.f, 130.f}, kMuted);

    const std::array<const char*, 3> enemies{{"Campus Slime", "Lab Robot", "Exam Phantom"}};
    ui::drawPanel(window_, {990.f, 95.f, 245.f, 58.f}, sf::Color(25, 43, 55, 235), sf::Color(70, 95, 110), 1.f);
    ui::drawCenteredText(window_, font_, std::string("Arena: ") + enemies[selectedEnemy_], 14, {1000.f, 105.f, 225.f, 38.f}, kGold, true);

    const int task = nearbyTask();
    if (task >= 0 && task < static_cast<int>(quests.size())) {
        const auto state = quests[task].state;
        const std::string action = state == QuestState::Available ? "Press E to accept" :
                                   state == QuestState::Completed ? "Press E to claim reward" :
                                   state == QuestState::Claimed ? "Mission completed" : "Press E to check progress";
        ui::drawPanel(window_, {420.f, 585.f, 650.f, 52.f}, sf::Color(34, 53, 70, 245), sf::Color(98, 128, 155), 1.f);
        ui::drawCenteredText(window_, font_, std::string("Mission point: ") + kTaskNames[task] + "  |  " + action, 16, {435.f, 592.f, 620.f, 38.f}, kGold, true);
    } else {
        const int location = nearbyLocation();
        if (location >= 0) {
            const std::array<const char*, 3> hints{{"Dormitory: press Space to rest", "Library: press Space to study", "Arena: press Space to battle"}};
            ui::drawPanel(window_, {420.f, 585.f, 650.f, 52.f}, sf::Color(34, 53, 70, 245), sf::Color(98, 128, 155), 1.f);
            ui::drawCenteredText(window_, font_, hints[location], 16, {435.f, 592.f, 620.f, 38.f}, kText, true);
        }
    }
}

void GameApp::renderInventory(sf::Vector2f mouse) {
    renderTopStatus();
    renderSidebar(mouse, "Backpack");
    ui::drawText(window_, font_, "Inventory Management", 30, {255.f, 88.f}, kText, true);
    ui::Button({1005.f, 88.f, 220.f, 38.f}, inventorySortByPrice_ ? "Sort: Price High" : "Sort: Type / ID").draw(window_, font_, mouse);
    const auto items = model_.inventory().view(inventorySortByPrice_);
    if (items.empty()) ui::drawCenteredText(window_, font_, "Backpack is empty", 24, {260.f, 160.f, 920.f, 400.f}, kMuted);
    for (std::size_t i = 0; i < items.size() && i < 7; ++i) {
        const float y = 145.f + static_cast<float>(i) * 72.f;
        ui::drawPanel(window_, {260.f, y, 940.f, 60.f}, i % 2 == 0 ? kPanel : kPanel2, sf::Color(62, 82, 109), 1.f);
        ui::drawText(window_, font_, items[i].name + "  x" + std::to_string(items[i].count), 19, {280.f, y + 8.f}, kText, true);
        ui::drawText(window_, font_, itemTypeName(items[i].type) + " | Value " + std::to_string(items[i].price), 13, {280.f, y + 36.f}, kMuted);
        ui::drawText(window_, font_, items[i].description, 14, {560.f, y + 20.f}, sf::Color(190, 205, 223));
        ui::Button({1010.f, y + 12.f, 90.f, 36.f}, "Use").draw(window_, font_, mouse);
        ui::Button({1110.f, y + 12.f, 90.f, 36.f}, "Delete").draw(window_, font_, mouse);
    }
}

void GameApp::renderShop(sf::Vector2f mouse) {
    renderTopStatus();
    renderSidebar(mouse, "Campus Shop");
    ui::drawText(window_, font_, "Shop System", 30, {255.f, 88.f}, kText, true);
    ui::drawText(window_, font_, "Products", 21, {260.f, 120.f}, kAccent, true);
    ui::drawText(window_, font_, "Your backpack (sell at 50%)", 21, {825.f, 120.f}, kGold, true);

    const auto& stock = model_.shop().stock();
    for (std::size_t i = 0; i < stock.size(); ++i) {
        const auto item = createItemById(stock[i].itemId);
        const float y = 145.f + static_cast<float>(i) * 72.f;
        ui::drawPanel(window_, {255.f, y, 560.f, 60.f}, kPanel, sf::Color(61, 83, 108), 1.f);
        ui::drawText(window_, font_, item->name(), 18, {272.f, y + 8.f}, kText, true);
        ui::drawText(window_, font_, item->description(), 13, {272.f, y + 35.f}, kMuted);
        ui::drawText(window_, font_, std::to_string(item->price()) + " G", 16, {625.f, y + 20.f}, kGold, true);
        ui::Button({710.f, y + 12.f, 90.f, 36.f}, "Buy").draw(window_, font_, mouse);
    }

    const auto items = model_.inventory().view(true);
    for (std::size_t i = 0; i < items.size() && i < 6; ++i) {
        const float y = 145.f + static_cast<float>(i) * 72.f;
        ui::drawPanel(window_, {825.f, y, 390.f, 60.f}, kPanel, sf::Color(61, 83, 108), 1.f);
        ui::drawText(window_, font_, items[i].name + " x" + std::to_string(items[i].count), 16, {842.f, y + 9.f}, kText, true);
        ui::drawText(window_, font_, "Sell " + std::to_string(std::max(1, items[i].price / 2)) + " G", 14, {842.f, y + 35.f}, kMuted);
        ui::Button({1120.f, y + 12.f, 80.f, 36.f}, "Sell").draw(window_, font_, mouse);
    }
}

void GameApp::renderQuests(sf::Vector2f mouse) {
    renderTopStatus();
    renderSidebar(mouse, "Quest Center");
    ui::drawText(window_, font_, "Task System", 30, {255.f, 88.f}, kText, true);
    const auto quests = model_.questRecords();
    for (std::size_t i = 0; i < quests.size(); ++i) {
        const float y = 135.f + static_cast<float>(i) * 125.f;
        ui::drawPanel(window_, {260.f, y, 950.f, 105.f}, kPanel, sf::Color(69, 86, 116), 1.f);
        ui::drawText(window_, font_, quests[i].name, 22, {280.f, y + 12.f}, kText, true);
        ui::drawText(window_, font_, quests[i].description, 15, {280.f, y + 45.f}, kMuted);
        ui::drawText(window_, font_, "Progress " + std::to_string(quests[i].progress) + "/" + std::to_string(quests[i].targetCount), 15, {280.f, y + 72.f}, kAccent, true);
        ui::drawText(window_, font_, "Reward: " + std::to_string(quests[i].expReward) + " EXP + " + std::to_string(quests[i].goldReward) + " Gold", 14, {640.f, y + 72.f}, kGold);
        const std::string state = questStateName(quests[i].state);
        ui::drawText(window_, font_, state, 16, {875.f, y + 18.f}, quests[i].state == QuestState::Completed ? kGreen : kMuted, true);
        ui::Button action({1050.f, y + 34.f, 150.f, 42.f}, quests[i].state == QuestState::Available ? "Accept" : (quests[i].state == QuestState::Completed ? "Claim" : state));
        action.setEnabled(quests[i].state == QuestState::Available || quests[i].state == QuestState::Completed);
        action.draw(window_, font_, mouse);
    }
}

void GameApp::renderBattle(sf::Vector2f mouse) {
    renderTopStatus();
    if (!model_.hasActiveBattle()) {
        ui::drawCenteredText(window_, font_, "No active battle", 30, {0.f, 100.f, 1280.f, 500.f}, kMuted);
        return;
    }
    const BattleState& battle = *model_.battle();
    const Enemy& enemy = battle.enemy();

    ui::drawPanel(window_, {60.f, 90.f, 1160.f, 500.f}, sf::Color(20, 29, 44, 245), sf::Color(84, 76, 119), 2.f);
    ui::drawText(window_, font_, "BATTLE", 32, {570.f, 105.f}, sf::Color(235, 211, 255), true);

    drawIconCircle(window_, {330.f, 310.f}, 92.f, sf::Color(53, 119, 178), sf::Color(102, 197, 255));
    ui::drawCenteredText(window_, font_, "YOU", 26, {250.f, 280.f, 160.f, 60.f}, sf::Color::White, true);
    ui::drawText(window_, font_, model_.player().name(), 22, {260.f, 420.f}, kText, true);
    ui::drawBar(window_, {235.f, 465.f, 250.f, 24.f}, static_cast<float>(model_.player().hp()) / model_.player().maxHp(), kRed, font_, "HP " + std::to_string(model_.player().hp()) + "/" + std::to_string(model_.player().maxHp()));
    ui::drawText(window_, font_, "ATK " + std::to_string(model_.player().attack()) + "   DEF " + std::to_string(model_.player().defense()), 16, {275.f, 505.f}, kMuted);

    drawIconCircle(window_, {940.f, 310.f}, 92.f, sf::Color(126, 54, 91), sf::Color(246, 117, 162));
    ui::drawCenteredText(window_, font_, "AI", 30, {860.f, 280.f, 160.f, 60.f}, sf::Color::White, true);
    ui::drawText(window_, font_, enemy.name(), 22, {855.f, 420.f}, kText, true);
    ui::drawBar(window_, {815.f, 465.f, 250.f, 24.f}, static_cast<float>(enemy.hp()) / enemy.maxHp(), sf::Color(204, 79, 110), font_, "HP " + std::to_string(enemy.hp()) + "/" + std::to_string(enemy.maxHp()));
    ui::drawText(window_, font_, enemy.archetype() + " | Turn " + std::to_string(battle.turns()), 16, {855.f, 505.f}, kMuted);

    if (battle.turns() > 0) {
        const AIChoice& ai = battle.lastAIChoice();
        ui::drawText(window_, font_, "AI decision utility: " + std::to_string(ai.utility), 15, {545.f, 285.f}, kAccent, true);
        ui::drawWrappedText(window_, font_, ai.reason, 14, {520.f, 320.f}, 245.f, kMuted);
    }

    if (battle.finished()) {
        const std::string outcome = battle.playerWon() ? "VICTORY" : (battle.escaped() ? "ESCAPED" : "DEFEAT");
        ui::drawCenteredText(window_, font_, outcome, 44, {450.f, 520.f, 380.f, 75.f}, battle.playerWon() ? kGreen : (battle.escaped() ? kAccent : kRed), true);
        ui::Button({520.f, 625.f, 240.f, 48.f}, "Return to Campus").draw(window_, font_, mouse);
    } else {
        ui::Button({250.f, 615.f, 160.f, 48.f}, "Attack").draw(window_, font_, mouse);
        ui::Button skill({430.f, 615.f, 160.f, 48.f}, "Skill CD " + std::to_string(battle.skillCooldown()));
        skill.setEnabled(battle.skillCooldown() == 0);
        skill.draw(window_, font_, mouse);
        ui::Button({610.f, 615.f, 160.f, 48.f}, "Guard").draw(window_, font_, mouse);
        ui::Button({790.f, 615.f, 160.f, 48.f}, "Use Potion").draw(window_, font_, mouse);
        ui::Button({970.f, 615.f, 160.f, 48.f}, "Escape 55%").draw(window_, font_, mouse);
    }
}

void GameApp::renderAnalytics(sf::Vector2f mouse) {
    renderTopStatus();
    renderSidebar(mouse, "Data Center");
    ui::drawText(window_, font_, "Game Data Visualization", 30, {255.f, 88.f}, kText, true);
    ui::Button({1010.f, 88.f, 190.f, 38.f}, "Refresh from SQLite").draw(window_, font_, mouse);

    std::vector<float> levels, gold;
    for (const auto& s : model_.stats()) {
        levels.push_back(static_cast<float>(s.level));
        gold.push_back(static_cast<float>(s.gold));
    }
    ui::drawLineChart(window_, {255.f, 145.f, 450.f, 240.f}, levels, kAccent, font_, "Level Growth Curve");
    ui::drawLineChart(window_, {730.f, 145.f, 480.f, 240.f}, gold, kGold, font_, "Gold Change Curve");

    ui::drawPanel(window_, {255.f, 410.f, 450.f, 230.f}, kPanel, sf::Color(69, 91, 122), 1.f);
    ui::drawText(window_, font_, "Battle Statistics", 22, {275.f, 430.f}, kText, true);
    ui::drawText(window_, font_, "Total battles: " + std::to_string(battleSummary_.total), 18, {285.f, 475.f}, kMuted);
    ui::drawText(window_, font_, "Wins: " + std::to_string(battleSummary_.wins), 18, {285.f, 510.f}, kGreen, true);
    ui::drawText(window_, font_, "Losses: " + std::to_string(battleSummary_.losses), 18, {285.f, 545.f}, kRed, true);
    ui::drawText(window_, font_, "Escapes: " + std::to_string(battleSummary_.escapes), 18, {285.f, 580.f}, kAccent, true);
    const int avg = battleSummary_.total > 0 ? battleSummary_.totalTurns / battleSummary_.total : 0;
    ui::drawText(window_, font_, "Average turns: " + std::to_string(avg), 18, {475.f, 510.f}, kMuted);

    ui::drawPanel(window_, {730.f, 410.f, 480.f, 230.f}, kPanel, sf::Color(69, 91, 122), 1.f);
    ui::drawText(window_, font_, "Recent Battle Records (SQLite)", 22, {750.f, 430.f}, kText, true);
    float y = 475.f;
    if (battleSummary_.recent.empty()) ui::drawText(window_, font_, "No battle history yet", 17, {760.f, y}, kMuted);
    for (const auto& h : battleSummary_.recent) {
        ui::drawText(window_, font_, h.result + " | " + h.enemyName + " | " + std::to_string(h.turns) + " turns", 15, {760.f, y}, h.result == "WIN" ? kGreen : kMuted);
        y += 28.f;
    }
}

void GameApp::renderNetwork(sf::Vector2f mouse) {
    renderTopStatus();
    renderSidebar(mouse, "TCP Network");
    ui::drawText(window_, font_, "Online Leaderboard Demo", 30, {255.f, 88.f}, kText, true);
    ui::drawText(window_, font_, networkStatus_, 16, {255.f, 120.f}, kMuted);
    ui::Button({330.f, 145.f, 230.f, 46.f}, "Submit My Score").draw(window_, font_, mouse);
    ui::Button({580.f, 145.f, 230.f, 46.f}, "Refresh Top 10").draw(window_, font_, mouse);

    ui::drawPanel(window_, {280.f, 225.f, 870.f, 390.f}, kPanel, sf::Color(69, 91, 122), 1.f);
    ui::drawText(window_, font_, "Rank", 17, {315.f, 245.f}, kMuted, true);
    ui::drawText(window_, font_, "Player", 17, {420.f, 245.f}, kMuted, true);
    ui::drawText(window_, font_, "Score", 17, {700.f, 245.f}, kMuted, true);
    ui::drawText(window_, font_, "Level", 17, {860.f, 245.f}, kMuted, true);
    ui::drawText(window_, font_, "Wins", 17, {1010.f, 245.f}, kMuted, true);
    float y = 290.f;
    for (std::size_t i = 0; i < leaderboard_.size(); ++i) {
        const sf::Color rowColor = i == 0 ? kGold : kText;
        ui::drawText(window_, font_, std::to_string(i + 1), 18, {325.f, y}, rowColor, true);
        ui::drawText(window_, font_, leaderboard_[i].name, 18, {420.f, y}, rowColor);
        ui::drawText(window_, font_, std::to_string(leaderboard_[i].score), 18, {700.f, y}, rowColor, true);
        ui::drawText(window_, font_, std::to_string(leaderboard_[i].level), 18, {875.f, y}, rowColor);
        ui::drawText(window_, font_, std::to_string(leaderboard_[i].wins), 18, {1025.f, y}, rowColor);
        y += 34.f;
    }
    if (leaderboard_.empty()) ui::drawCenteredText(window_, font_, "Run CampusRPGServer, then refresh", 20, {300.f, 330.f, 830.f, 120.f}, kMuted);
}


void GameApp::renderToast() {
    if (toast_.empty() || toastClock_.getElapsedTime().asSeconds() > toastDuration_) return;
    sf::Text measure(toast_, font_, 16);
    const float width = std::min(840.f, measure.getLocalBounds().width + 50.f);
    const sf::FloatRect rect{(1280.f - width) / 2.f, 675.f, width, 34.f};
    ui::drawPanel(window_, rect, sf::Color(8, 13, 22, 235), sf::Color(89, 123, 160), 1.f);
    ui::drawCenteredText(window_, font_, truncate(toast_, 100), 15, rect, kText);
}

void GameApp::setScreen(Screen screen) {
    screen_ = screen;
    if (screen_ == Screen::Analytics) refreshAnalytics();
}

void GameApp::saveNow(const std::string& reason) {
    if (!database_.isOpen()) return;
    std::string error;
    if (database_.save(model_, error)) setToast(reason + " completed");
    else setToast("Save failed: " + error, 5.f);
}

bool GameApp::loadSave() {
    std::string error;
    if (!database_.isOpen()) { setToast("Database is not available"); return false; }
    if (!database_.load(model_, error)) {
        setToast(error, 5.f);
        return false;
    }
    setToast("Save loaded");
    return true;
}

void GameApp::performBattleAction(const std::string& action) {
    ActionResult result;
    if (action == "attack") result = model_.battleAttack();
    else if (action == "skill") result = model_.battleSkill();
    else if (action == "guard") result = model_.battleGuard();
    else if (action == "escape") result = model_.battleEscape();
    else if (action == "potion") {
        int itemId = model_.inventory().count(3) > 0 ? 3 : (model_.inventory().count(4) > 0 ? 4 : (model_.inventory().count(2) > 0 ? 2 : 1));
        result = model_.battleUseItem(itemId);
        if (result.success) audio_.play("heal");
    }
    if (result.success && action != "potion") audio_.play("hit");
    setToast(result.message, 4.f);
    if (result.battleFinished) {
        const bool escaped = model_.battle() && model_.battle()->escaped();
        audio_.play(result.playerWon ? "victory" : (escaped ? "click" : "defeat"));
        saveNow("Battle result saved");
        refreshAnalytics();
    }
}

void GameApp::refreshAnalytics() {
    std::string error;
    battleSummary_ = database_.battleSummary(error);
    if (!error.empty()) setToast("Analytics error: " + error, 5.f);
}

void GameApp::refreshLeaderboard() {
    std::string response;
    if (leaderboardClient_.top("127.0.0.1", 53000, leaderboard_, response)) {
        networkStatus_ = response;
        setToast("Leaderboard refreshed");
    } else {
        networkStatus_ = response;
        setToast(response, 5.f);
    }
}

void GameApp::submitScore() {
    const auto& p = model_.player();
    std::string response;
    if (leaderboardClient_.submit("127.0.0.1", 53000, {p.name(), p.score(), p.level(), p.wins()}, response)) {
        networkStatus_ = response;
        setToast("Score submitted");
        refreshLeaderboard();
    } else {
        networkStatus_ = response;
        setToast(response, 5.f);
    }
}

void GameApp::setToast(std::string message, float seconds) {
    toast_ = std::move(message);
    toastDuration_ = seconds;
    toastClock_.restart();
}

} // namespace campus
