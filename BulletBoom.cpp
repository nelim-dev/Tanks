#include <SFML/Graphics.hpp>
#include <windows.h>
#include <stdlib.h>
#include <SFML/Audio.hpp>
#include"sstream"
#include "map.h"
#include "Bullet.h"
#include "BulletBoom.h"

    BulletBoom::~BulletBoom() {
        delete boomClock;
    }
    BulletBoom::BulletBoom(float BX, float BY, String F, float BW, float BH) {
        boomClock = new Clock();//часы для взрыва
        File = F;
        x = BX;
        y = BY;
        w = BW;
        h = BH;
        image.loadFromFile("images/" + File);
        image.createMaskFromColor(Color(255, 255, 255));
        texture.loadFromImage(image);//закидываем наше изображение в текстуру
        sprite.setTexture(texture);//заливаем спрайт текстурой
        sprite.setTextureRect(IntRect(0, 0, w, h));  //Задаем спрайту один прямоугольник для вывода
        sprite.setOrigin(w / 2, h / 2);//делаем началом координат центр спрайта
        sprite.setPosition(x, y);//задаем положение спрайта в пространстве
    }

    int  BulletBoom::getTime() {
        time = boomClock->getElapsedTime().asMilliseconds();
        return time;
    }

    void  BulletBoom::BoomUpdate() {
        time = boomClock->getElapsedTime().asMilliseconds();
        if (time < 700) {
            time = time / 100;//делим на 100 для удобства расчетов анимации
            sprite.setTextureRect(IntRect(50 * time, 0, w, h));//происходит переход к слеудющему кадру в зависимости от времени
        }
        else {
            sprite.setTextureRect(IntRect(0, 0, 0, 0));//когда взрыва заканчивается он пропадает из виду
        }
    }
    Sprite  BulletBoom::getSprite() {
        return sprite;
    }