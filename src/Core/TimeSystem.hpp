#pragma once
#include <string>
#include <cstdio>

struct GameTime {
    int year = 1;
    int day = 1;
    int hour = 6;
    int minute = 0;
    
    float accumulator = 0.0f; // Acumulador de tempo real (segundos)

    std::string toString() const {
        char buf[64];
        snprintf(buf, 64, "Year %d, Day %d - %02d:%02d", year, day, hour, minute);
        return std::string(buf);
    }
};

class TimeSystem {
public:
    float timeScale = 1.0f; // 1.0 = 1 minuto de jogo por segundo real? 
    // Vamos definir: 1 segundo real = X minutos de jogo.
    // Se timeScale = 1.0, entao 1 seg real = 1 min jogo.
    // Se timeScale = 60.0, entao 1 seg real = 1 hora jogo.
    
    bool paused = false;
    GameTime currentTime;

    void update(float dt) {
        if (paused) return;

        currentTime.accumulator += dt * timeScale;
        
        // Cada 1.0f no acumulador = 1 minuto no jogo
        while (currentTime.accumulator >= 1.0f) {
            currentTime.accumulator -= 1.0f;
            tickMinute();
        }
    }

    void tickMinute() {
        currentTime.minute++;
        if (currentTime.minute >= 60) {
            currentTime.minute = 0;
            currentTime.hour++;
            if (currentTime.hour >= 24) {
                currentTime.hour = 0;
                currentTime.day++;
                if (currentTime.day > 365) { // Simplificado
                    currentTime.day = 1;
                    currentTime.year++;
                }
            }
        }
    }
};
