#ifndef TREE_VIEW_HPP
#define TREE_VIEW_HPP

#include "tree.hpp"

#include <SFML/Graphics.hpp>

#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

// Draws a tree with SFML
template <typename T, int K>
class tree_view {
public:
    explicit tree_view(const tree<T, K>& shown) {
        if (!font.loadFromFile("assets/FiraSans-Regular.ttf")) {
            throw std::runtime_error("Cannot open the font. Run the program from the project folder.");
        }
        place(shown.get_root(), 0);
    }

    // Opens a window and returns when it is closed
    void show(const std::string& title) {
        sf::RenderWindow window(sf::VideoMode(width(), height()), title, sf::Style::Titlebar | sf::Style::Close);
        window.setFramerateLimit(30);
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) window.close();
            }
            draw(window);
            window.display();
        }
    }

    void draw(sf::RenderTarget& target) const {
        target.clear(sf::Color(250, 250, 252));
        for (const auto& [current, position] : positions) {
            for (const node<T>* child : current->get_children()) {
                const sf::Vertex line[] = {{position, LINE_COLOR}, {positions.at(child), LINE_COLOR}};
                target.draw(line, 2, sf::Lines);
            }
        }
        for (const auto& [current, position] : positions) draw_node(target, *current, position);
    }

    unsigned width() const { return static_cast<unsigned>(MARGIN * 2 + (leaves > 0 ? leaves - 1 : 0) * COLUMN); }
    unsigned height() const { return static_cast<unsigned>(MARGIN * 2 + levels * ROW); }

private:
    static constexpr float RADIUS = 38, COLUMN = 100, ROW = 120, MARGIN = 100;
    static inline const sf::Color LINE_COLOR{120, 130, 150};

    sf::Font font;
    std::map<const node<T>*, sf::Vector2f> positions;
    int leaves = 0, levels = 0;

    // Every leaf gets its own column, and a father stands in the middle above his children
    float place(const node<T>* current, int level) {
        if (current == nullptr) return 0;
        levels = std::max(levels, level);
        float x;
        if (current->get_children().empty()) {
            x = MARGIN + static_cast<float>(leaves++) * COLUMN;
        } else {
            const float first = place(current->get_children().front(), level + 1);
            float last = first;
            for (std::size_t i = 1; i < current->get_children().size(); ++i) {
                last = place(current->get_children()[i], level + 1);
            }
            x = (first + last) / 2;
        }
        positions[current] = {x, MARGIN + static_cast<float>(level) * ROW};
        return x;
    }

    void draw_node(sf::RenderTarget& target, const node<T>& current, sf::Vector2f position) const {
        sf::CircleShape circle(RADIUS, 60);
        circle.setOrigin(RADIUS, RADIUS);
        circle.setPosition(position);
        circle.setFillColor(sf::Color(37, 99, 235));
        target.draw(circle);

        std::ostringstream value;
        value << current.get_value();
        sf::Text text(value.str(), font, 18);
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2, bounds.top + bounds.height / 2);
        text.setPosition(position);
        target.draw(text);
    }
};

#endif
