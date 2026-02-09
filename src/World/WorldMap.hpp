#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "FastNoiseLite.h"

#include <string>

struct City {
    std::string name;
    sf::Vector2i position;
    int population;
    int armySize;
};

struct Kingdom {
    int id;
    std::string name;
    sf::Color color;
    int capitalCityId = -1;
};

struct Agent {
    int id;
    std::string name;
    sf::Vector2f position;
    sf::Vector2f destination;
    bool isMoving = false;
    float speed = 10.0f; // Pixels (km) per hour? Vamos definir unidades depois.
    sf::Color color = sf::Color::Red;
};

class WorldMap {
public:
    WorldMap(unsigned int width, unsigned int height);
    
    // Gera o mapa base usando ruído
    void generateTerrain(int seed);
    
    // Gera fronteiras políticas (Voronoi)
    void generatePolitcs(int numKingdoms);

    // Retorna entidade no pixel (x,y)
    int getKingdomId(int x, int y) const;
    Kingdom* getKingdom(int id);
    City* getCityNear(sf::Vector2f pos, float radius);
    
    // Agents
    void spawnAgent(sf::Vector2f pos, std::string name);
    Agent* getAgentNear(sf::Vector2f pos, float radius);
    
    void setShowPoliticalOverlay(bool show) { m_showPoliticalOverlay = show; }
    
    void update(float dt); // dt em "Horas de jogo" ou similar
    void render(sf::RenderWindow& window);
    
    sf::Vector2u getSize() const { return {m_width, m_height}; }

private:
    unsigned int m_width;
    unsigned int m_height;
    int m_seed = 0;
    
    // Geographics
    std::vector<float> m_heightMap; 
    std::vector<float> m_temperatureMap; 
    std::vector<float> m_moistureMap; 

    // Politics
    std::vector<int> m_politicalMap; // ID do reino por pixel
    std::vector<Kingdom> m_kingdoms;
    std::vector<City> m_cities;
    std::vector<Agent> m_agents;

    // Visuals
    sf::VertexArray m_terrainVertices; 
    sf::VertexArray m_politicalVertices; // Visualização das fronteiras/cores
    bool m_showPoliticalOverlay = false;

    sf::Color getBiomeColor(float height, float temp, float moisture);
};
