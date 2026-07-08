#pragma once

#include "campus/Core.hpp"
#include "campus/Database.hpp"
#include "campus/Network.hpp"
#include "campus/Services.hpp"

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <unordered_map>
#include <vector>

namespace campus {

class GameApp {
public:
    GameApp();
    ~GameApp();
    int run();

private:
    enum class Screen { Menu, Create, Map, Inventory, Shop, Quests, Battle, Analytics, Network };

    class AudioManager {
    public:
        void load();
        void play(const std::string& name);
        void toggleMusic();
        bool musicEnabled() const noexcept { return musicEnabled_; }
    private:
        std::unordered_map<std::string, sf::SoundBuffer> buffers_;
        sf::Sound effect_;
        sf::Music music_;
        bool musicEnabled_{true};
    };

    void processEvent(const sf::Event& event);
    void handleClick(sf::Vector2f point);
    void update();
    void render();

    void renderMenu(sf::Vector2f mouse);
    void renderCreate(sf::Vector2f mouse);
    void renderSidebar(sf::Vector2f mouse, const std::string& title);
    void renderTopStatus();
    void renderMap(sf::Vector2f mouse);
    void renderInventory(sf::Vector2f mouse);
    void renderShop(sf::Vector2f mouse);
    void renderQuests(sf::Vector2f mouse);
    void renderBattle(sf::Vector2f mouse);
    void renderAnalytics(sf::Vector2f mouse);
    void renderNetwork(sf::Vector2f mouse);
    void renderToast();

    void updateMapMovement(float dt);
    int nearbyTask() const;
    int nearbyLocation() const;
    bool mapPositionBlocked(sf::Vector2f position) const;
    void interactMapTask();
    void interactMapLocation();

    void setScreen(Screen screen);
    void saveNow(const std::string& reason);
    bool loadSave();
    void performBattleAction(const std::string& action);
    void refreshAnalytics();
    void refreshLeaderboard();
    void submitScore();
    void setToast(std::string message, float seconds = 3.f);

    sf::RenderWindow window_;
    sf::Font font_;
    std::string fontPath_;
    GameModel model_;
    Database database_;
    AutoSaveService autoSave_;
    TimedEventService timedEvents_;
    LeaderboardClient leaderboardClient_;
    AudioManager audio_;

    Screen screen_{Screen::Menu};
    sf::Vector2f mapPlayer_{625.f, 375.f};
    int mapFacing_{2};
    int selectedEnemy_{0};
    int lastNearTask_{-1};
    std::string nameInput_;
    bool inventorySortByPrice_{false};
    BattleSummary battleSummary_;
    std::vector<ScoreEntry> leaderboard_;
    std::string networkStatus_{"Server: 127.0.0.1:53000"};
    std::string toast_;
    sf::Clock toastClock_;
    float toastDuration_{0.f};
    sf::Clock libraryCooldown_;
    sf::Clock frameClock_;
};

} // namespace campus
