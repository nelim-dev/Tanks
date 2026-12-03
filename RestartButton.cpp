#include <SFML/Graphics.hpp>
#include <windows.h>
#include <stdlib.h>
#include <SFML/Audio.hpp>
#include "sstream"
#include "RestartButton.h"
using namespace sf;


RestartButton::RestartButton(String File, Window* W) {
        window = W;
        image.loadFromFile("images/" + File);//запихиваем в image наше изображение вместо File мы передадим то, что пропишем при создании объекта. ¬ нашем случае "hero.png" и получитс€ запись идентична€ 	image.loadFromFile("images/hero/png");
        texture.loadFromImage(image);//закидываем наше изображение в текстуру
        sprite.setTexture(texture);//заливаем спрайт текстурой;
        sprite.setPosition(450 - (162 / 2), 1010 - (52 + 51));
        sprite.setTextureRect(IntRect(0, 0, 162, 41));

    }

    bool RestartButton::getStatus() {//провер€ем нажата ли кнопка, если да , то возвращаем true
        if (IntRect(450 - (162 / 2), 1010 - (52 + 51), 162, 41).contains(Mouse::getPosition(*window))) {
            if (Mouse::isButtonPressed(Mouse::Left)) {
                return true;
            }
        }
        return false;
    }


    Sprite RestartButton::getSprite() {//изображение дл€ отрисовки кнопки
        return sprite;
    }