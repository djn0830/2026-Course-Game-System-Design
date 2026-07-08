#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

namespace campus::ui {

bool loadSystemFont(sf::Font& font, std::string& loadedPath);

class Button {
public:
    Button() = default;
    Button(sf::FloatRect bounds, std::string label);

    void setBounds(sf::FloatRect bounds) { bounds_ = bounds; }
    void setLabel(std::string label) { label_ = std::move(label); }
    void setEnabled(bool enabled) noexcept { enabled_ = enabled; }
    bool enabled() const noexcept { return enabled_; }
    const sf::FloatRect& bounds() const noexcept { return bounds_; }
    const std::string& label() const noexcept { return label_; }

    bool contains(sf::Vector2f point) const;
    void draw(sf::RenderTarget& target, const sf::Font& font, sf::Vector2f mouse) const;

private:
    sf::FloatRect bounds_{};
    std::string label_;
    bool enabled_{true};
};

void drawPanel(sf::RenderTarget& target, sf::FloatRect bounds, sf::Color fill, sf::Color outline = sf::Color::Transparent, float thickness = 0.f);
void drawText(sf::RenderTarget& target, const sf::Font& font, const std::string& text, unsigned size, sf::Vector2f position, sf::Color color = sf::Color::White, bool bold = false);
void drawCenteredText(sf::RenderTarget& target, const sf::Font& font, const std::string& text, unsigned size, sf::FloatRect area, sf::Color color = sf::Color::White, bool bold = false);
void drawBar(sf::RenderTarget& target, sf::FloatRect bounds, float ratio, sf::Color fill, const sf::Font& font, const std::string& label);
void drawWrappedText(sf::RenderTarget& target, const sf::Font& font, const std::string& text, unsigned size, sf::Vector2f position, float width, sf::Color color = sf::Color::White, float lineGap = 5.f);
void drawLineChart(sf::RenderTarget& target, sf::FloatRect bounds, const std::vector<float>& values, sf::Color lineColor, const sf::Font& font, const std::string& title);

} // namespace campus::ui
