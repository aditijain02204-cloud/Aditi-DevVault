
#include <SFML/Graphics.hpp>
#include <optional>
#include <cmath>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include <cctype>

struct SecurityEvent
{
    int id;
    std::string time;
    std::string severity;
    std::string message;
    sf::Color color;
};

bool eventMatches(const SecurityEvent& event,
    const std::string& activeFilter, const std::string& searchText)
{
    if (activeFilter != "ALL" && event.severity != activeFilter)
        return false;

    std::string searchLower = searchText;
    std::transform(searchLower.begin(), searchLower.end(),
        searchLower.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

    std::string searchable = event.severity + " " +
        event.message + " " + event.time;
    std::transform(searchable.begin(), searchable.end(),
        searchable.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });

    return searchLower.empty() ||
        searchable.find(searchLower) != std::string::npos;
}

void drawText(sf::RenderWindow& window, sf::Font& font,
    const std::string& content, unsigned int size,
    sf::Vector2f position, sf::Color color)
{
    sf::Text text(font, content, size);
    text.setPosition(position);
    text.setFillColor(color);
    window.draw(text);
}

void drawCard(sf::RenderWindow& window, sf::Font& font,
    sf::Vector2f position, std::string label,
    std::string value, sf::Color accent)
{
    sf::RectangleShape card({ 290.f, 100.f });
    card.setPosition(position);
    card.setFillColor(sf::Color(13, 27, 48));
    card.setOutlineThickness(1.5f);
    card.setOutlineColor(accent);

    window.draw(card);

    drawText(window, font, label, 15,
        { position.x + 18.f, position.y + 14.f },
        sf::Color(170, 190, 210));

    drawText(window, font, value, 30,
        { position.x + 18.f, position.y + 48.f }, accent);
}

void drawConnection(sf::RenderWindow& window,
    sf::Vector2f start, sf::Vector2f end)
{
    float dx = end.x - start.x;
    float dy = end.y - start.y;

    float length = std::sqrt(dx * dx + dy * dy);
    float angle = std::atan2(dy, dx) * 180.f / 3.14159f;

    sf::RectangleShape line({ length, 2.f });
    line.setOrigin({ 0.f, 1.f });
    line.setPosition(start);
    line.setRotation(sf::degrees(angle));
    line.setFillColor(sf::Color(0, 190, 200, 100));

    window.draw(line);
}

void drawGlowNode(sf::RenderWindow& window,
    sf::Vector2f center, float pulse)
{
    float radius = 30.f + pulse * 5.f;

    sf::CircleShape outer(radius);
    outer.setPosition({ center.x - radius, center.y - radius });
    outer.setFillColor(sf::Color(0, 220, 200, 25));

    sf::CircleShape middle(20.f);
    middle.setPosition({ center.x - 20.f, center.y - 20.f });
    middle.setFillColor(sf::Color(0, 220, 200, 65));

    sf::CircleShape inner(11.f);
    inner.setPosition({ center.x - 11.f, center.y - 11.f });
    inner.setFillColor(sf::Color(0, 255, 230));

    window.draw(outer);
    window.draw(middle);
    window.draw(inner);
}

void drawParticle(sf::RenderWindow& window,
    sf::Vector2f start, sf::Vector2f end, float progress)
{
    float x = start.x + (end.x - start.x) * progress;
    float y = start.y + (end.y - start.y) * progress;

    sf::CircleShape particle(4.f);
    particle.setPosition({ x - 4.f, y - 4.f });
    particle.setFillColor(sf::Color(140, 255, 245));

    window.draw(particle);
}

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 1000u, 700u }),
        "CyberSentinel - Security Dashboard"
    );

    sf::Font font;

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        return 1;

    sf::RectangleShape header({ 1000.f, 85.f });
    header.setFillColor(sf::Color(13, 25, 45));

    sf::Vector2f nodes[] = {
        { 140.f, 400.f },
        { 300.f, 340.f },
        { 510.f, 400.f },
        { 220.f, 550.f },
        { 440.f, 550.f }
    };

    int startNodes[] = { 0, 1, 0, 3, 4, 1 };
    int endNodes[] = { 1, 2, 3, 4, 2, 4 };

    int normalCount = 0;
    int warningCount = 0;
    int highRiskCount = 0;

    std::vector<SecurityEvent> events;
    int nextEventId = 1;
    int selectedEventId = -1;

    std::mt19937 randomEngine(std::random_device{}());
    std::uniform_int_distribution<int> severityRandom(1, 10);

    sf::Clock clock;
    sf::Clock eventClock;
    sf::Clock trafficClock;

    std::vector<float> trafficHistory;

    std::uniform_int_distribution<int> trafficRandom(10, 100);

    bool paused = false;
    std::string activeFilter = "ALL";
    std::string searchText = "";
    bool searchActive = false;
    int eventScrollOffset = 0;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::P)
                {
                    paused = !paused;
                    eventClock.restart();
                }
                else if (key->code == sf::Keyboard::Key::Backspace && searchActive)
                {
                    if (!searchText.empty()) searchText.pop_back();
                }
                else if (key->code == sf::Keyboard::Key::Escape)
                {
                    searchText.clear();
                    searchActive = false;
                }
            }

            if (const auto* textEvent =
                event->getIf<sf::Event::TextEntered>())
            {
                if (searchActive && textEvent->unicode >= 32 &&
                    textEvent->unicode <= 126 && searchText.size() < 28)
                    searchText += static_cast<char>(textEvent->unicode);
            }
            if (const auto* wheel =
                event->getIf<sf::Event::MouseWheelScrolled>())
            {
                if (wheel->position.x >= 650 &&
                    wheel->position.x <= 970 &&
                    wheel->position.y >= 260 &&
                    wheel->position.y <= 630)
                {
                    if (wheel->delta < 0)
                        eventScrollOffset++;

                    else if (wheel->delta > 0 &&
                        eventScrollOffset > 0)
                        eventScrollOffset--;
                }
            }
            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f mousePos(
                        static_cast<float>(mouse->position.x),
                        static_cast<float>(mouse->position.y)
                    );
                    // Clear Activity Log button click
                    if (mousePos.x >= 895.f && mousePos.x <= 970.f &&
                        mousePos.y >= 380.f && mousePos.y <= 405.f)
                    {
                        events.clear();
                        selectedEventId = -1;
                        eventScrollOffset = 0;
                    }

                    if (mousePos.x >= 670.f && mousePos.x <= 970.f &&
                        mousePos.y >= 340.f && mousePos.y <= 373.f)
                    {
                        searchActive = true;
                    }
                    else
                    {
                        searchActive = false;
                        if (mousePos.y >= 305.f && mousePos.y <= 333.f)
                        {
                            if (mousePos.x >= 670.f && mousePos.x <= 718.f)
                                activeFilter = "ALL";
                            else if (mousePos.x >= 723.f && mousePos.x <= 788.f)
                                activeFilter = "NORMAL";
                            else if (mousePos.x >= 793.f && mousePos.x <= 858.f)
                                activeFilter = "WARNING";
                            else if (mousePos.x >= 863.f && mousePos.x <= 938.f)
                                activeFilter = "HIGH RISK";
                        }
                        else if (mousePos.x >= 665.f && mousePos.x <= 970.f &&
                            mousePos.y >= 382.f && mousePos.y < 542.f)
                        {
                            std::vector<int> visibleIndices;
                            for (int i = 0; i < static_cast<int>(events.size()); i++)
                            {
                                if (eventMatches(events[i], activeFilter, searchText))
                                    visibleIndices.push_back(i);
                            }

                            int row = static_cast<int>((mousePos.y - 382.f) / 40.f);
                            if (row >= 0 && row < 4 && row < static_cast<int>(visibleIndices.size()))
                                selectedEventId = events[visibleIndices[row]].id;
                        }
                    }
                }
            }
        }

        float time = clock.getElapsedTime().asSeconds();
        // Generate simulated traffic data
        if (trafficClock.getElapsedTime().asSeconds() >= 0.25f)
        {
            float traffic = static_cast<float>(
                trafficRandom(randomEngine));

            trafficHistory.push_back(traffic);

            if (trafficHistory.size() > 40)
                trafficHistory.erase(trafficHistory.begin());

            trafficClock.restart();
        }

        // Generate simulated events every 2 seconds
        if (!paused &&
            eventClock.getElapsedTime().asSeconds() >= 2.f)
        {
            int severity = severityRandom(randomEngine);

            SecurityEvent newEvent;
            newEvent.id = nextEventId++;
            newEvent.time = "T+" + std::to_string(
                static_cast<int>(time)) + "s";

            if (severity <= 6)
            {
                newEvent.severity = "NORMAL";
                newEvent.message = "Routine network activity";
                newEvent.color = sf::Color(0, 230, 180);
                normalCount++;
            }
            else if (severity <= 9)
            {
                newEvent.severity = "WARNING";
                newEvent.message = "Unusual traffic pattern";
                newEvent.color = sf::Color(255, 190, 60);
                warningCount++;
            }
            else
            {
                newEvent.severity = "HIGH RISK";
                newEvent.message = "Risk threshold exceeded";
                newEvent.color = sf::Color(255, 80, 100);
                highRiskCount++;
            }

            events.insert(events.begin(), newEvent);

           

            eventClock.restart();
        }

        window.clear(sf::Color(5, 12, 27));

        // Header
        window.draw(header);

        drawText(window, font, "CYBER SENTINEL",
            29, { 30.f, 18.f }, sf::Color(0, 240, 220));

        drawText(window, font, "NETWORK SECURITY MONITOR",
            13, { 32.f, 55.f }, sf::Color(140, 165, 190));

        drawText(window, font,
            paused ? "PAUSED" : "SYSTEM ONLINE",
            16, { 790.f, 32.f },
            paused ? sf::Color(255, 190, 60)
            : sf::Color(0, 255, 160));

        // Threat cards
        drawCard(window, font, { 30.f, 105.f },
            "NORMAL EVENTS", std::to_string(normalCount),
            sf::Color(0, 230, 180));

        drawCard(window, font, { 355.f, 105.f },
            "WARNING EVENTS", std::to_string(warningCount),
            sf::Color(255, 190, 60));

        drawCard(window, font, { 680.f, 105.f },
            "HIGH RISK EVENTS", std::to_string(highRiskCount),
            sf::Color(255, 80, 100));

        // Network panel
        sf::RectangleShape networkPanel({ 590.f, 370.f });
        networkPanel.setPosition({ 30.f, 260.f });
        networkPanel.setFillColor(sf::Color(10, 22, 40));
        networkPanel.setOutlineThickness(1.f);
        networkPanel.setOutlineColor(sf::Color(25, 65, 85));

        window.draw(networkPanel);

        drawText(window, font, "LIVE NETWORK MAP",
            17, { 50.f, 275.f }, sf::Color(0, 220, 210));

        // Activity panel
        sf::RectangleShape activityPanel({ 320.f, 370.f });
        activityPanel.setPosition({ 650.f, 260.f });
        activityPanel.setFillColor(sf::Color(10, 22, 40));
        activityPanel.setOutlineThickness(1.f);
        activityPanel.setOutlineColor(sf::Color(25, 65, 85));

        window.draw(activityPanel);

        drawText(window, font, "LIVE ACTIVITY LOG",
            17, { 670.f, 275.f }, sf::Color(0, 220, 210));
        // Severity Filter Buttons

        std::string filters[] = {
            "ALL", "NORMAL", "WARNING", "HIGH RISK"
        };

        float buttonX[] = { 670.f, 723.f, 793.f, 863.f };
        float buttonWidth[] = { 48.f, 65.f, 65.f, 75.f };

        for (int i = 0; i < 4; i++)
        {
            sf::RectangleShape button(
                { buttonWidth[i], 28.f }
            );

            button.setPosition({ buttonX[i], 305.f });

            if (activeFilter == filters[i])
                button.setFillColor(sf::Color(0, 100, 110));
            else
                button.setFillColor(sf::Color(20, 38, 58));

            button.setOutlineThickness(1.f);
            button.setOutlineColor(sf::Color(0, 180, 190));

            window.draw(button);

            drawText(window, font, filters[i], 9,
                { buttonX[i] + 4.f, 312.f },
                sf::Color::White);
        }
        // Search input box
        sf::RectangleShape searchBox({ 300.f, 30.f });
        searchBox.setPosition({ 670.f, 340.f });
        searchBox.setFillColor(sf::Color(16, 32, 50));
        searchBox.setOutlineThickness(1.5f);
        searchBox.setOutlineColor(searchActive
            ? sf::Color(0, 240, 220) : sf::Color(45, 85, 105));
        window.draw(searchBox);
        // Clear Activity Button
        sf::RectangleShape clearButton({ 75.f, 25.f });
        clearButton.setPosition({ 895.f, 380.f });
        clearButton.setFillColor(sf::Color(65, 25, 40));
        clearButton.setOutlineThickness(1.f);
        clearButton.setOutlineColor(sf::Color(255, 80, 100));

        window.draw(clearButton);

        drawText(window, font, "CLEAR", 11,
            { 912.f, 385.f }, sf::Color(255, 120, 140));

        drawText(window, font,
            searchText.empty() ? "Search events..." : searchText,
            12, { 680.f, 347.f },
            searchText.empty() ? sf::Color(120, 150, 170) : sf::Color::White);

        // Network connections
        for (int i = 0; i < 6; i++)
        {
            drawConnection(window,
                nodes[startNodes[i]], nodes[endNodes[i]]);
        }

        // Moving particles
        for (int i = 0; i < 6; i++)
        {
            float progress = std::fmod(
                time * 0.35f + i * 0.17f, 1.f);

            drawParticle(window,
                nodes[startNodes[i]],
                nodes[endNodes[i]], progress);
        }

        // Glowing nodes
        for (int i = 0; i < 5; i++)
        {
            float pulse =
                (std::sin(time * 3.f + i) + 1.f) / 2.f;

            drawGlowNode(window, nodes[i], pulse);
        }

        // Simulated Traffic Graph
        drawText(window, font, "SIMULATED TRAFFIC",
            12, { 50.f, 570.f }, sf::Color(0, 220, 210));

        // Graph background
        sf::RectangleShape graphBackground({ 540.f, 38.f });
        graphBackground.setPosition({ 50.f, 595.f });
        graphBackground.setFillColor(sf::Color(8, 18, 34));
        graphBackground.setOutlineThickness(1.f);
        graphBackground.setOutlineColor(sf::Color(25, 65, 85));
        window.draw(graphBackground);

        // Horizontal grid lines
        for (int i = 1; i <= 2; i++)
        {
            sf::RectangleShape gridLine({ 538.f, 1.f });
            gridLine.setPosition({
                51.f,
                590.f + i * 12.f
                });
            gridLine.setFillColor(sf::Color(30, 55, 75));
            window.draw(gridLine);
        }

        // Draw traffic graph line
        if (trafficHistory.size() >= 2)
        {
            float graphWidth = 530.f;
            float graphHeight = 30.f;

            for (int i = 1;
                i < static_cast<int>(trafficHistory.size());
                i++)
            {
                float x1 = 55.f +
                    (i - 1) * graphWidth /
                    (trafficHistory.size() - 1);

                float x2 = 55.f +
                    i * graphWidth /
                    (trafficHistory.size() - 1);

                float y1 = 624.f -
                    trafficHistory[i - 1] *
                    graphHeight / 100.f;

                float y2 = 624.f -
                    trafficHistory[i] *
                    graphHeight / 100.f;

                drawConnection(window,
                    { x1, y1 }, { x2, y2 });
            }
        }


        // Activity Log: severity filter + text search + event selection
        std::vector<int> visibleEventIndices;
        for (int i = 0; i < static_cast<int>(events.size()); i++)
        {
            if (eventMatches(events[i], activeFilter, searchText))
                visibleEventIndices.push_back(i);
        }

        int displayedEvents = 0;
        for (int index : visibleEventIndices)
        {
            if (displayedEvents >= 4)
                break;

            const SecurityEvent& event = events[index];
            float y = 382.f + displayedEvents * 40.f;

            if (event.id == selectedEventId)
            {
                sf::RectangleShape selectedRow({ 300.f, 38.f });
                selectedRow.setPosition({ 660.f, y - 2.f });
                selectedRow.setFillColor(sf::Color(0, 65, 75));
                selectedRow.setOutlineThickness(1.f);
                selectedRow.setOutlineColor(sf::Color(0, 190, 190));
                window.draw(selectedRow);
            }

            drawText(window, font,
                event.time + "  " + event.severity,
                12, { 670.f, y }, event.color);
            drawText(window, font, event.message,
                11, { 670.f, y + 18.f }, sf::Color(170, 190, 210));
            displayedEvents++;
        }

        if (displayedEvents == 0)
            drawText(window, font, "No matching events",
                12, { 670.f, 385.f }, sf::Color(130, 155, 175));

        // Selected event details panel
        sf::RectangleShape detailsPanel({ 300.f, 70.f });
        detailsPanel.setPosition({ 660.f, 548.f });
        detailsPanel.setFillColor(sf::Color(13, 27, 48));
        detailsPanel.setOutlineThickness(1.f);
        detailsPanel.setOutlineColor(sf::Color(0, 150, 165));
        window.draw(detailsPanel);

        drawText(window, font, "EVENT DETAILS", 11,
            { 670.f, 553.f }, sf::Color(0, 220, 210));

        const SecurityEvent* selectedEvent = nullptr;
        for (const SecurityEvent& event : events)
        {
            if (event.id == selectedEventId)
            {
                selectedEvent = &event;
                break;
            }
        }

        if (selectedEvent != nullptr)
        {
            drawText(window, font,
                selectedEvent->time + "  |  " + selectedEvent->severity,
                10, { 670.f, 570.f }, selectedEvent->color);
            drawText(window, font, selectedEvent->message,
                10, { 670.f, 588.f }, sf::Color(190, 205, 220));
        }
        else
        {
            drawText(window, font, "Click an event above to view details",
                10, { 670.f, 577.f }, sf::Color(130, 155, 175));
        }

        drawText(window, font,
            paused ? "P: RESUME SIMULATION" : "P: PAUSE SIMULATION",
            12, { 670.f, 635.f },
            sf::Color(120, 160, 185));

        drawText(window, font,
            "EDUCATIONAL SIMULATION - NOT REAL NETWORK MONITORING",
            11, { 270.f, 665.f },
            sf::Color(100, 130, 155));

        window.display();
    }

    return 0;
}
