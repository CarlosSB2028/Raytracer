/*
** EPITECH PROJECT, 2025
** main.cpp
** File description:
** _
*/

#include <iostream>
#include "../includes/Parser.hpp"
#include <SFML/Graphics.hpp>
#include <thread>

static void displaySFML(int width, int height, Parser &parser)
{
    Camera cam = parser.getCamera();
    Sphere s = parser.getSpheres()[0];
    std::cout << "SFML mode activated" << std::endl;
    sf::RenderWindow window(sf::VideoMode(width, height), "Ray Tracer");
    sf::Image image;
    double u, v = 0;

    image.create(width, height, sf::Color::Black);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            u = static_cast<double>(x) / (width - 1);
            v = static_cast<double>(y) / (height - 1);

            Math::Ray r = cam.ray(u, v);
            double t1 = s.hits(r);
            sf::Color color1 = sf::Color(s.getColor().r, s.getColor().g, s.getColor().b);
            double t2/* = s2.hits(r)*/;
            double t3/* = p.hits(r)*/;
            /*if (t3 != -1 && (t1 == -1 || t3 < t1) && (t2 == -1 || t3 < t2)) {
                image.setPixel(x, y, p.getColor()); // Hit: Plane color
            } else if (t2 != -1 && (t1 == -1 || t2 < t1)) {
                image.setPixel(x, y, s2.getColor()); // Hit: Sphere 2 color
            } else*/ if (t1 != -1) {
                image.setPixel(x, y, color1); // Hit: Sphere 1 color
            } else {
                image.setPixel(x, y, sf::Color::Black); // Miss: Black pixel
            }
        }
    }
    sf::Texture texture;
    texture.loadFromImage(image);
    sf::Sprite sprite(texture);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape))
                window.close();
        }
        window.clear();
        window.draw(sprite);
        window.display();
    }
}

int main(int, char **av)
{
    bool sfml = av[1] && std::string(av[1]) == "-sfml";
    Parser parser("config.cfg");
    parser.parse();
    std::cout << "Parsing completed successfully!" << std::endl;
    Camera cam = parser.getCamera();
    auto [width, height] = cam.getResolution();

    if (sfml) {
        std::thread sfmlThread([&]() {
            displaySFML(width, height, parser);
        });
        sfmlThread.join();
    }
    return 0;
}
