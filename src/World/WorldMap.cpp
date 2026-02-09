#include "WorldMap.hpp"
#include <iostream>
#include <cmath>
#include <random>
#include <limits>

WorldMap::WorldMap(unsigned int width, unsigned int height)
    : m_width(width), m_height(height) {
    m_terrainVertices.setPrimitiveType(sf::PrimitiveType::Points);
    m_terrainVertices.resize(width * height);
    
    m_politicalVertices.setPrimitiveType(sf::PrimitiveType::Points);
    m_politicalVertices.resize(width * height);
}

void WorldMap::generateTerrain(int seed) {
    m_seed = seed;
    // 1. Configurar Noise
    FastNoiseLite noiseHeight;
    noiseHeight.SetSeed(seed);
    noiseHeight.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
    noiseHeight.SetFrequency(0.01f);
    noiseHeight.SetFractalType(FastNoiseLite::FractalType_FBm);
    noiseHeight.SetFractalOctaves(5);

    FastNoiseLite noiseTemp;
    noiseTemp.SetSeed(seed + 1);
    noiseTemp.SetFrequency(0.02f);

    FastNoiseLite noiseMoisture;
    noiseMoisture.SetSeed(seed + 2);
    noiseMoisture.SetFrequency(0.03f);

    m_heightMap.resize(m_width * m_height);
    m_temperatureMap.resize(m_width * m_height);
    m_moistureMap.resize(m_width * m_height);
    
    for (unsigned int y = 0; y < m_height; ++y) {
        for (unsigned int x = 0; x < m_width; ++x) {
            float nx = (float)x;
            float ny = (float)y;

            float h = (noiseHeight.GetNoise(nx, ny) + 1.0f) * 0.5f;
            float t = (noiseTemp.GetNoise(nx, ny) + 1.0f) * 0.5f;
            float m = (noiseMoisture.GetNoise(nx, ny) + 1.0f) * 0.5f;
            
            // Mascara circular simples para evitar bordas feias (opcional)
            // Mas vamos deixar natural por enquanto.

            size_t index = x + y * m_width;
            m_heightMap[index] = h;
            m_temperatureMap[index] = t;
            m_moistureMap[index] = m;
            
            // Visual Terreno
            m_terrainVertices[index].position = sf::Vector2f(nx, ny);
            m_terrainVertices[index].color = getBiomeColor(h, t, m);
        }
    }
}

void WorldMap::generatePolitcs(int numKingdoms) {
    m_kingdoms.clear();
    m_cities.clear();
    m_politicalMap.assign(m_width * m_height, -1);

    std::mt19937 rng(m_seed + 100);
    std::uniform_int_distribution<int> distX(0, m_width - 1);
    std::uniform_int_distribution<int> distY(0, m_height - 1);

    // 1. Spawnar Capitais (Sementes Voronoi)
    // Tentar encontrar terra firme para spawns
    int validKingdoms = 0;
    int attempts = 0;
    
    while (validKingdoms < numKingdoms && attempts < 1000) {
        int cx = distX(rng);
        int cy = distY(rng);
        int idx = cx + cy * m_width;

        if (m_heightMap[idx] > 0.55f) { // Terra firme
            Kingdom k;
            k.id = validKingdoms;
            k.name = "Kingdom " + std::to_string(validKingdoms + 1);
            // Cor aleatória pastel
            k.color = sf::Color(100 + rng() % 155, 100 + rng() % 155, 100 + rng() % 155, 150);
            
            // Criar Capital
            City capital;
            capital.name = k.name + " City";
            capital.position = {cx, cy};
            capital.population = 1000 + rng() % 5000;
            
            m_cities.push_back(capital);
            k.capitalCityId = m_cities.size() - 1;

            m_kingdoms.push_back(k);
            validKingdoms++;
        }
        attempts++;
    }

    if (m_kingdoms.empty()) return;

    // 2. Voronoi Brute Force (Pixel flood)
    // Para cada pixel, ache a capital mais próxima
    for (unsigned int y = 0; y < m_height; ++y) {
        for (unsigned int x = 0; x < m_width; ++x) {
            size_t idx = x + y * m_width;
            
            if (m_heightMap[idx] < 0.55f) {
                // Oceano não tem reino (por enquanto)
                m_politicalVertices[idx].position = sf::Vector2f(x, y);
                m_politicalVertices[idx].color = sf::Color::Transparent;
                continue;
            }

            float minDist = std::numeric_limits<float>::max();
            int closestK = -1;

            for (const auto& k : m_kingdoms) {
                sf::Vector2i capPos = m_cities[k.capitalCityId].position;
                float dist = std::pow(x - capPos.x, 2) + std::pow(y - capPos.y, 2);
                if (dist < minDist) {
                    minDist = dist;
                    closestK = k.id;
                }
            }
            
            if (closestK != -1) {
                m_politicalMap[idx] = closestK;
                
                // Cor do pixel político
                // Blenda a cor do reino com a cor do terreno levemente?
                // Ou apenas mostra Overlay. Vamos fazer Overlay transparente.
                m_politicalVertices[idx].position = sf::Vector2f(x, y);
                
                // Detectar Borda (se vizinho for diferente)
                bool isBorder = false;
                if (x > 0 && m_politicalMap[idx - 1] != closestK) isBorder = true;
                if (y > 0 && m_politicalMap[idx - m_width] != closestK) isBorder = true;
                
                if (isBorder) {
                    m_politicalVertices[idx].color = sf::Color::Black; // Borda preta
                } else {
                    m_politicalVertices[idx].color = m_kingdoms[closestK].color;
                }
            }
        }
    }
}

sf::Color WorldMap::getBiomeColor(float h, float t, float m) {
    if (h < 0.4f) return sf::Color(30, 60, 150); 
    if (h < 0.5f) return sf::Color(60, 100, 200); 
    if (h < 0.55f) return sf::Color(210, 200, 150); 

    if (h > 0.85f) {
        if (t < 0.4f) return sf::Color(255, 255, 255); 
        return sf::Color(100, 90, 80); 
    }

    if (t < 0.3f) { 
        if (m > 0.5f) return sf::Color(200, 220, 230); 
        return sf::Color(150, 160, 170); 
    }
    
    if (t > 0.7f) { 
        if (m < 0.3f) return sf::Color(230, 200, 100); 
        if (m < 0.6f) return sf::Color(150, 200, 50); 
        return sf::Color(20, 100, 20); 
    }

    if (m < 0.3f) return sf::Color(180, 200, 100); 
    if (m < 0.6f) return sf::Color(50, 150, 50); 
    return sf::Color(30, 100, 30); 
}

int WorldMap::getKingdomId(int x, int y) const {
    if (x < 0 || y < 0 || x >= (int)m_width || y >= (int)m_height) return -1;
    return m_politicalMap[x + y * m_width];
}

Kingdom* WorldMap::getKingdom(int id) {
    if (id >= 0 && id < m_kingdoms.size()) {
        return &m_kingdoms[id];
    }
    return nullptr;
}

City* WorldMap::getCityNear(sf::Vector2f pos, float radius) {
    float r2 = radius * radius;
    for (auto& city : m_cities) {
        float dx = city.position.x - pos.x;
        float dy = city.position.y - pos.y;
        if (dx*dx + dy*dy <= r2) {
            return &city; // Retorna a primeira encontrada
        }
    }
    return nullptr;
}


void WorldMap::spawnAgent(sf::Vector2f pos, std::string name) {
    Agent a;
    a.id = m_agents.size();
    a.name = name;
    a.position = pos;
    a.destination = pos;
    a.isMoving = false;
    a.speed = 20.0f; // pixels/unidade de tempo
    a.color = sf::Color::Magenta;
    m_agents.push_back(a);
}

Agent* WorldMap::getAgentNear(sf::Vector2f pos, float radius) {
    float r2 = radius * radius;
    for (auto& agent : m_agents) {
        float dx = agent.position.x - pos.x;
        float dy = agent.position.y - pos.y;
        if (dx*dx + dy*dy <= r2) {
            return &agent;
        }
    }
    return nullptr;
}

void WorldMap::update(float dt) {
    // dt = delta time em "Horas" (ou minutos, dependendo do TimeSystem)
    // Se speed for pixels/hora e dt for horas, então move = speed * dt
    
    for (auto& agent : m_agents) {
        if (agent.isMoving) {
            sf::Vector2f dir = agent.destination - agent.position;
            float dist = std::sqrt(dir.x*dir.x + dir.y*dir.y);
            
            float moveDist = agent.speed * dt;
            
            if (moveDist >= dist) {
                agent.position = agent.destination;
                agent.isMoving = false;
            } else {
                dir /= dist; // Normalize
                agent.position += dir * moveDist;
            }
        }
    }
}

void WorldMap::render(sf::RenderWindow& window) {
    window.draw(m_terrainVertices);
    if (m_showPoliticalOverlay) { 
         window.draw(m_politicalVertices);
    }
    
    // Cidades
    sf::CircleShape cityShape(3.0f);
    cityShape.setOrigin({3.0f, 3.0f});
    cityShape.setFillColor(sf::Color::White);
    cityShape.setOutlineColor(sf::Color::Black);
    cityShape.setOutlineThickness(1.0f);
    
    for (const auto& city : m_cities) {
        cityShape.setPosition(sf::Vector2f(city.position.x, city.position.y));
        window.draw(cityShape);
    }
    
    // Agentes
    sf::CircleShape agentShape(4.0f);
    agentShape.setOrigin({4.0f, 4.0f});
    
    for (const auto& agent : m_agents) {
        agentShape.setFillColor(agent.color);
        agentShape.setPosition(agent.position);
        
        // Desenhar linha de destino
        if (agent.isMoving) {
            sf::Vertex line[] = {
                {agent.position, sf::Color(255, 255, 255, 100)},
                {agent.destination, sf::Color(255, 255, 255, 100)}
            };
            window.draw(line, 2, sf::PrimitiveType::Lines);
        }
        
        window.draw(agentShape);
    }
}
