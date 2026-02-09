#include "imgui/imgui.h"
#include "imgui-sfml/imgui-SFML.h"
#include "World/WorldMap.hpp"
#include "Core/TimeSystem.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "NovelWorld - Dev Build");
    window.setFramerateLimit(60);
    
    if (!ImGui::SFML::Init(window)) return -1;

    TimeSystem timeSystem;

    // Inicializar Mapa
    WorldMap world(300, 300); 
    int currentSeed = 12345;
    int numKingdoms = 5;
    
    world.generateTerrain(currentSeed);
    world.generatePolitcs(numKingdoms);

    // Câmera (View)
    sf::View cameraView = window.getDefaultView();
    sf::Vector2f oldPos;
    bool isPanning = false;

    float zoomLevel = 1.0f;
    
    // UI State
    bool showPolitical = true;

    sf::Clock deltaClock;
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Zoom
            if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                if (wheel->wheel == sf::Mouse::Wheel::Vertical) {
                    if (wheel->delta > 0) {
                        zoomLevel *= 0.9f;
                    } else {
                        zoomLevel *= 1.1f;
                    }
                    cameraView.setSize(window.getDefaultView().getSize() * zoomLevel);
                }
            }
            
            // Pan
            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseBtn->button == sf::Mouse::Button::Middle || mouseBtn->button == sf::Mouse::Button::Right) {
                    isPanning = true;
                    oldPos = window.mapPixelToCoords(sf::Mouse::getPosition(window), cameraView);
                }
            }
            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonReleased>()) {
                 if (mouseBtn->button == sf::Mouse::Button::Middle || mouseBtn->button == sf::Mouse::Button::Right) {
                    isPanning = false;
                }
            }
            if (const auto* mouseMove = event->getIf<sf::Event::MouseMoved>()) {
                if (isPanning) {
                    sf::Vector2f newPos = window.mapPixelToCoords(sf::Mouse::getPosition(window), cameraView);
                    sf::Vector2f delta = oldPos - newPos;
                    cameraView.move(delta);
                     // Atualiza oldPos para o novo mouse RELATIVO à view movida? 
                     // Não, mapPixelToCoords já considera a view atualizada se a chamarmos de novo,
                     // mas aqui queremos o delta. O jeito clássico é:
                     // oldPos é fixo no mundo quando clicou? Não, estamos arrastando.
                     // A lógica correta simples:
                     // 1. Pega pos atual do mouse no mundo.
                     // 2. Subtrai da pos antiga.
                     // 3. Move view.
                     // 4. Re-lê oldPos na nova view (cancelando o movimento relativo do mouse na tela, mantendo o "world drag"). 
                     // Simplificação: apenas re-ler oldPos depois do move.
                     oldPos = window.mapPixelToCoords(sf::Mouse::getPosition(window), cameraView);
                }
            }
        }

        sf::Time dt = deltaClock.restart();
        ImGui::SFML::Update(window, dt);
        
        // Update Game Logic
        timeSystem.update(dt.asSeconds());

        // UI: Time Control
        ImGui::Begin("Simulation Control");
        ImGui::Text("%s", timeSystem.currentTime.toString().c_str());
        
        if (ImGui::Button(timeSystem.paused ? "Play" : "Pause")) {
            timeSystem.paused = !timeSystem.paused;
        }
        ImGui::SameLine();
        ImGui::SliderFloat("Speed", &timeSystem.timeScale, 0.1f, 100.0f, "%.1fx");
        
        if (ImGui::Button(">")) timeSystem.timeScale = 10.0f;
        ImGui::SameLine();
        if (ImGui::Button(">>")) timeSystem.timeScale = 50.0f;
        ImGui::SameLine();
        if (ImGui::Button(">>>")) timeSystem.timeScale = 200.0f;
        
        ImGui::End();

        // UI: World Gen
        ImGui::Begin("World Generation");
        
        if (ImGui::InputInt("Seed", &currentSeed)) { }
        ImGui::SliderInt("Kingdoms", &numKingdoms, 1, 20);
        
        if (ImGui::Button("Regenerate World")) {
            world.generateTerrain(currentSeed);
            world.generatePolitcs(numKingdoms);
        }
        
        ImGui::Separator();
        ImGui::Checkbox("Show Politics", &showPolitical);

        ImGui::Text("Controls:");
        ImGui::Text("- Scroll: Zoom");
        ImGui::Text("- Right/Middle Click: Pan");
        ImGui::End();

        window.clear(sf::Color(20, 20, 30));
        
        window.setView(cameraView);
        // Hack simples para alternar visibilidade interna
        // Idealmente teríamos setters na classe WorldMap
        // Vou assumir que você vai adicionar setter ou passar param no render.
        // Vamos alterar o render para aceitar o flag por enquanto no replace abaixo
        // Mas como não mudei a assinatura do render no .hpp, melhor adicionar um método set
        // Ou desenhar manualmente.
        // Espere, eu adicionei 'bool m_showPoliticalOverlay' no header mas não um setter.
        // Vou adicionar um setter rapido via ferramenta ou só reescrever o render call se eu tivesse mudado a assinatura.
        // Vou reescrever o WorldMap.hpp rapidinho para ser publico ou ter setter?
        // Vou apenas desenhar o terreno, e se showPolitical, desenhar overlay.
        // O metodo render() desenha tudo. Preciso de um setShowPolitics.
        
        // Vamos assumir que adicionei setShowPoliticalOverlay no hpp? Não adicionei.
        // Erro meu. Vou corrigir o HPP na próxima instrução.
        // Por enquanto, chamo world.render(window) e ele usa o valor interno (def false).
        // Preciso atualizar o valor interno.
        // Vou fazer um const_cast feio ou adicionar o método.
        // Melhor adicionar o método na próxima tool call.
        
        // Atualizar estado visual
        world.setShowPoliticalOverlay(showPolitical);
        
        // Lógica de Seleção
        static Kingdom* selectedKingdom = nullptr;
        static City* selectedCity = nullptr;
        static Agent* selectedAgent = nullptr;

        // Processar Input Mouse (Clique Principal - Seleção)
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::GetIO().WantCaptureMouse) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f worldPos = window.mapPixelToCoords(mousePos, cameraView);
            
            // 0. Tentar Agente
            Agent* hoveredAgent = world.getAgentNear(worldPos, 6.0f);
            if (hoveredAgent) {
                selectedAgent = hoveredAgent;
                selectedCity = nullptr;
                selectedKingdom = nullptr;
            } else {
                // 1. Tentar selecionar Cidade
                City* hoveredCity = world.getCityNear(worldPos, 5.0f); // Raio de 5 pixels
                if (hoveredCity) {
                    selectedCity = hoveredCity;
                    selectedKingdom = nullptr; // Foco na cidade
                    selectedAgent = nullptr;
                } else {
                    // 2. Tentar selecionar Reino
                    int kId = world.getKingdomId((int)worldPos.x, (int)worldPos.y);
                    if (kId != -1) {
                        selectedKingdom = world.getKingdom(kId);
                        selectedCity = nullptr;
                        selectedAgent = nullptr;
                    } else {
                        // Clicou no mar ou fora -> Deselect all? 
                        // Ou manter seleção se for apenas pan. 
                        // Vamos limpar seleção.
                        selectedKingdom = nullptr;
                        selectedCity = nullptr;
                        selectedAgent = nullptr;
                    }
                }
            }
        }
        
        // Processar Input Mouse (Clique Direito - Movimento)
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) && !ImGui::GetIO().WantCaptureMouse) {
            if (selectedAgent) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                sf::Vector2f worldPos = window.mapPixelToCoords(mousePos, cameraView);
                selectedAgent->destination = worldPos;
                selectedAgent->isMoving = true;
            }
        }

        // Painel Inspector
        ImGui::Begin("Inspector");
        if (selectedAgent) {
             ImGui::TextColored(ImVec4(1,0,1,1), "Entity: AGENT");
             ImGui::Text("Name: %s", selectedAgent->name.c_str());
             ImGui::InputFloat("Speed", &selectedAgent->speed);
             if (selectedAgent->isMoving) {
                 ImGui::Text("Status: Moving...");
                 if (ImGui::Button("Stop")) selectedAgent->isMoving = false;
             } else {
                 ImGui::Text("Status: Idle");
             }
        }
        else if (selectedCity) {
            ImGui::TextColored(ImVec4(0,1,1,1), "Entity: City");
            char buf[64];
            snprintf(buf, 64, "%s", selectedCity->name.c_str());
            if (ImGui::InputText("Name", buf, 64)) selectedCity->name = buf;
            
            ImGui::InputInt("Population", &selectedCity->population);
            ImGui::InputInt("Army Size", &selectedCity->armySize);
            ImGui::Text("Pos: %d, %d", selectedCity->position.x, selectedCity->position.y);
            
            if (ImGui::Button("Spawn Hero Here")) {
                world.spawnAgent(sf::Vector2f(selectedCity->position.x, selectedCity->position.y), "Hero of " + selectedCity->name);
            }
        } 
        else if (selectedKingdom) {
            ImGui::TextColored(ImVec4(1,0.5,0,1), "Entity: Kingdom");
            char buf[64];
            snprintf(buf, 64, "%s", selectedKingdom->name.c_str());
            if (ImGui::InputText("Name", buf, 64)) selectedKingdom->name = buf;
            
            ImGui::ColorEdit4("Color", (float*)&selectedKingdom->color); 
            ImGui::Text("ID: %d", selectedKingdom->id);
        } else {
            ImGui::Text("Select an entity to inspect.");
        }
        ImGui::End();
        
        // Atualizar Mundo com TimeScale
        // dt.asSeconds() é tempo real. Multiplicamos por timeScale para ter "Game Seconds" ou "Game Hours"
        // Vamos assumir arbitrariamente que 1.0f no acumulador é 1 hora para movimento?
        // Ou simplesmente passar dt * timeScale.
        world.update(dt.asSeconds() * timeSystem.timeScale);
        
        world.render(window); 
        
        window.setView(window.getDefaultView()); 
        ImGui::SFML::Render(window);
        
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
