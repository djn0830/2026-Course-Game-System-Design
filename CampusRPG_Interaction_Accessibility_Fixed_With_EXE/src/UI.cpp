#include "campus/UI.hpp"

#include <algorithm>
#include <filesystem>
#include <sstream>

namespace campus::ui {
namespace {
const sf::Color kButton{46, 66, 98};
const sf::Color kButtonHover{68, 94, 135};
const sf::Color kButtonDisabled{48, 52, 61};
const sf::Color kOutline{94, 119, 154};
}

bool loadSystemFont(sf::Font& font, std::string& loadedPath) {
    const std::vector<std::string> candidates{
        "assets/fonts/NotoSansSC-Regular.otf",
        "C:/Windows/Fonts/msyh.ttc",
        "C:/Windows/Fonts/msyhbd.ttc",
        "C:/Windows/Fonts/simhei.ttf",
        "/System/Library/Fonts/PingFang.ttc",
        "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };
    for (const auto& path : candidates) {
        if (std::filesystem::exists(path) && font.loadFromFile(path)) {
            loadedPath = path;
            return true;
        }
    }
    loadedPath.clear();
    return false;
}

Button::Button(sf::FloatRect bounds, std::string label) : bounds_(bounds), label_(std::move(label)) {}

bool Button::contains(sf::Vector2f point) const {
    return enabled_ && bounds_.contains(point);
}

void Button::draw(sf::RenderTarget& target, const sf::Font& font, sf::Vector2f mouse) const {
    sf::RectangleShape shape({bounds_.width, bounds_.height});
    shape.setPosition(bounds_.left, bounds_.top);
    shape.setFillColor(!enabled_ ? kButtonDisabled : (contains(mouse) ? kButtonHover : kButton));
    shape.setOutlineThickness(1.f);
    shape.setOutlineColor(enabled_ ? kOutline : sf::Color(75, 75, 82));
    target.draw(shape);
    drawCenteredText(target, font, label_, 18, bounds_, enabled_ ? sf::Color::White : sf::Color(140, 140, 145), true);
}

void drawPanel(sf::RenderTarget& target, sf::FloatRect bounds, sf::Color fill, sf::Color outline, float thickness) {
    sf::RectangleShape shape({bounds.width, bounds.height});
    shape.setPosition(bounds.left, bounds.top);
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(thickness);
    target.draw(shape);
}

void drawText(sf::RenderTarget& target, const sf::Font& font, const std::string& text, unsigned size, sf::Vector2f position, sf::Color color, bool bold) {
    sf::Text drawable(text, font, size);
    drawable.setPosition(position);
    drawable.setFillColor(color);
    if (bold) drawable.setStyle(sf::Text::Bold);
    target.draw(drawable);
}

void drawCenteredText(sf::RenderTarget& target, const sf::Font& font, const std::string& text, unsigned size, sf::FloatRect area, sf::Color color, bool bold) {
    sf::Text drawable(text, font, size);
    drawable.setFillColor(color);
    if (bold) drawable.setStyle(sf::Text::Bold);
    const sf::FloatRect local = drawable.getLocalBounds();
    drawable.setOrigin(local.left + local.width / 2.f, local.top + local.height / 2.f);
    drawable.setPosition(area.left + area.width / 2.f, area.top + area.height / 2.f);
    target.draw(drawable);
}

void drawBar(sf::RenderTarget& target, sf::FloatRect bounds, float ratio, sf::Color fill, const sf::Font& font, const std::string& label) {
    ratio = std::max(0.f, std::min(1.f, ratio));
    drawPanel(target, bounds, sf::Color(32, 38, 49), sf::Color(77, 88, 107), 1.f);
    sf::RectangleShape value({bounds.width * ratio, bounds.height});
    value.setPosition(bounds.left, bounds.top);
    value.setFillColor(fill);
    target.draw(value);
    drawCenteredText(target, font, label, 14, bounds, sf::Color::White, true);
}

void drawWrappedText(sf::RenderTarget& target, const sf::Font& font, const std::string& text, unsigned size, sf::Vector2f position, float width, sf::Color color, float lineGap) {
    std::istringstream words(text);
    std::string word;
    std::string line;
    float y = position.y;
    while (words >> word) {
        const std::string candidate = line.empty() ? word : line + " " + word;
        sf::Text measure(candidate, font, size);
        if (measure.getLocalBounds().width > width && !line.empty()) {
            drawText(target, font, line, size, {position.x, y}, color);
            y += static_cast<float>(size) + lineGap;
            line = word;
        } else {
            line = candidate;
        }
    }
    if (!line.empty()) drawText(target, font, line, size, {position.x, y}, color);
}

void drawLineChart(sf::RenderTarget& target, sf::FloatRect bounds, const std::vector<float>& values, sf::Color lineColor, const sf::Font& font, const std::string& title) {
    drawPanel(target, bounds, sf::Color(22, 29, 42), sf::Color(69, 87, 116), 1.f);
    drawText(target, font, title, 16, {bounds.left + 12.f, bounds.top + 8.f}, sf::Color(220, 230, 244), true);
    if (values.size() < 2) {
        drawCenteredText(target, font, "Not enough data yet", 15, bounds, sf::Color(150, 160, 178));
        return;
    }
    const float chartLeft = bounds.left + 18.f;
    const float chartTop = bounds.top + 38.f;
    const float chartWidth = bounds.width - 36.f;
    const float chartHeight = bounds.height - 55.f;
    const auto [minIt, maxIt] = std::minmax_element(values.begin(), values.end());
    float minValue = *minIt;
    float maxValue = *maxIt;
    if (maxValue - minValue < 0.001f) maxValue = minValue + 1.f;

    for (int i = 0; i <= 4; ++i) {
        const float y = chartTop + chartHeight * static_cast<float>(i) / 4.f;
        sf::Vertex line[] = {sf::Vertex({chartLeft, y}, sf::Color(55, 65, 82)), sf::Vertex({chartLeft + chartWidth, y}, sf::Color(55, 65, 82))};
        target.draw(line, 2, sf::Lines);
    }

    sf::VertexArray points(sf::LineStrip, values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        const float x = chartLeft + chartWidth * static_cast<float>(i) / static_cast<float>(values.size() - 1);
        const float normalized = (values[i] - minValue) / (maxValue - minValue);
        const float y = chartTop + chartHeight * (1.f - normalized);
        points[i].position = {x, y};
        points[i].color = lineColor;
    }
    target.draw(points);
    drawText(target, font, std::to_string(static_cast<int>(maxValue)), 12, {bounds.left + bounds.width - 55.f, chartTop - 4.f}, sf::Color(155, 168, 190));
    drawText(target, font, std::to_string(static_cast<int>(minValue)), 12, {bounds.left + bounds.width - 55.f, chartTop + chartHeight - 15.f}, sf::Color(155, 168, 190));
}

} // namespace campus::ui
