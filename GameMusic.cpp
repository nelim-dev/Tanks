#include <SFML/Graphics.hpp>
#include <windows.h>
#include <stdlib.h>
#include <SFML/Audio.hpp>
#include"sstream"
#include "map.h"
#include "Bullet.h"
#include "BulletBoom.h"
#include "Player.h"
#include "PlayerInterface.h"
#include "GameSound.h"
#include "GameMusic.h"

GameMusic::~GameMusic() {
        delete music;
    }

GameMusic::GameMusic(String M, String File, Window* W) {
        window = W;
        music->openFromFile(M);
        music->setVolume(10);
        music->play();
        image.loadFromFile("images/" + File);//запихиваем в image наше изображение вместо File мы передадим то, что пропишем при создании объекта.
        texture.loadFromImage(image);//закидываем наше изображение в текстуру
        sprite.setTexture(texture);//заливаем спрайт текстурой;
        sprite.setPosition(450 - 26, 1010 - 52);
        sprite.setTextureRect(IntRect(51, 0, 55, 42));

    }

    void GameMusic::MusicTurnOffOrOn() {//включить музыку если выключена, выключить если включена
        if (IntRect(450 - 26, 1010 - 50, 55, 42).contains(Mouse::getPosition(*window))) {//если мышь входит в область кнопки
            if (Mouse::isButtonPressed(Mouse::Left)) {//и нажимается левая кнопка мыши
                time = musicClock.getElapsedTime().asMilliseconds();
                if (time > 150) {//если прошло больше 150 миллисекунд с момента прошлого изменения(нужно чтобы оно не включалось/выключалось по несколько раз за нажатие)
                    musicClock.restart();
                    if (music->getStatus() == sf::Music::Playing) {//выкл
                        music->stop();
                        sprite.setTextureRect(IntRect(0, 0, 50, 42));
                    }
                    else {
                        music->play();
                        sprite.setTextureRect(IntRect(51, 0, 55, 42));//вкл
                    }
                }
            }
        }
    }

    Sprite GameMusic::getSprite() {
        return sprite;
    }
