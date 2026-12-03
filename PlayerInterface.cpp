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


    PlayerInterface::~PlayerInterface() {
        delete PlayerText;
        delete LifeText;
        delete Life;
        delete BulletReloadText;
        delete BulletText;
    }
    PlayerInterface::PlayerInterface(Font* F, int PNumber, int X, int Y) {
        x = X;
        y = Y;
        font = F;
        std::ostringstream PlayerNumber;
        PlayerNumber << PNumber;
        String ImageFile = "InterfaceBar.png";
        image.loadFromFile("images/" + ImageFile);//запихиваем в image наше изображение вместо File мы передадим то, что пропишем при создании объекта. В нашем случае "hero.png" и получится запись идентичная 	image.loadFromFile("images/hero/png");
        image.createMaskFromColor(Color(0, 0, 0));//убираем ненужный темно-синий цвет, эта тень мне показалась не красивой.
        texture.loadFromImage(image);//закидываем наше изображение в текстуру
        sprite.setTexture(texture);//заливаем спрайт текстурой
        sprite.setTextureRect(IntRect(0, 0, 184, 22)); //Задаем спрайту один прямоугольник для вывода одного льва, а не кучи львов сразу. IntRect - приведение типов

        PlayerText = new Text("Player" + PlayerNumber.str(), *font, 22);

        PlayerText->setPosition(x + 50, y + 10);

        LifeText = new Text("     Life:", *font, 22);

        LifeText->setPosition(x, y + 42);

        Life = new Text("", *font, 16);
        Life->setPosition(x + 100, y + 48);

        BulletReloadText = new Text("Reload:", *font, 22);

        BulletReloadText->setPosition(x, y + 74);

        BulletText = new Text("", *font, 16);
        BulletText->setPosition(x + 100, y + 80);
    }

    void PlayerInterface::setBulletClock(int Bclockms) {//часы для шкалы перезарядки
        bulletclockMs = Bclockms;
    }

    void PlayerInterface::setBulletLife(bool BLife) {//существует ли пуля, если да , то цвет другой (символизирует что пулю выпустить нельзя, несмотря на закончившееся время перезарядки)
        BulletLife = BLife;
    }

    void PlayerInterface::setTankLife(int Life) {//здоровье танка
        TankLife = Life;
    }

    void PlayerInterface::PlayerUpdate() {//обновленик шкалы здоровья
        std::ostringstream PlayerLife;
        PlayerLife << TankLife;//текст кол-во очков жизни
        sprite.setPosition(x + 82, y + 48);
        if (TankLife > 0) {
            Life->setString(PlayerLife.str() + "/10");
            sprite.setTextureRect(IntRect(2, 59, 18 * TankLife, 18));//в зависимости от кол-ва очков жизни рисуем только часть спрайта 1/10 для 1 хп и т.п.
        }
        else {
            Life->setString("0/10");//если у танка 0 жизней (его не существует(не у кого уже взять здоровье))
            sprite.setTextureRect(IntRect(2, 59, 0, 0));//0 область
        }
    }

    void PlayerInterface::BulletUpdate() {//обновление пули
        sprite.setPosition(x + 82, y + 80);

        if (BulletLife) {//если снаряд существует, то другой цвет символизирующийц невозможность выстрела даже при заполенной шкале пока снаряд существует
            sprite.setTextureRect(IntRect(2, 22, 18 * bulletclockMs / 100, 18));//плавно заполняет шкалу от пройденного времени
        }
        else {//если пуля не существует то цвет символизирующий возможность выстрела при заполненной шкале
            sprite.setTextureRect(IntRect(2, 40, 18 * bulletclockMs / 100, 18));
        }

    }

    void PlayerInterface::Draw(RenderWindow* window) {//отрисовка интерфейса
        sprite.setTextureRect(IntRect(0, 0, 184, 22));
        sprite.setPosition(x + 80, y + 46);
        window->draw(sprite);
        PlayerUpdate();
        window->draw(sprite);
        sprite.setTextureRect(IntRect(0, 0, 184, 22));
        sprite.setPosition(x + 80, y + 78);
        window->draw(sprite);
        BulletUpdate();
        window->draw(sprite);
        window->draw(*PlayerText);
        window->draw(*LifeText);
        window->draw(*Life);
        window->draw(*BulletReloadText);
        window->draw(*BulletText);
    }