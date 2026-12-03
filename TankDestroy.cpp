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
#include "TankDestroy.h"

TankDestroy::~TankDestroy() {
        if (hitclock != NULL) {
            delete hitclock;
        }
    }

    TankDestroy::TankDestroy(float PX, float PY, int DIR, String F, Map* GameMap, int TDir, int BDir) {
        BulletDir = BDir;
        TankDir = TDir;
        hit = true;
        GMap = GameMap;
        hitdistance = 0;
        x = PX;
        y = PY;
        TankX = PX;
        TankY = PY;
        recliningdir = DIR;
        File = F;
        image.loadFromFile("images/" + File);//запихиваем в image наше изображение вместо File мы передадим то, что пропишем при создании объекта.
        image.createMaskFromColor(Color(0, 0, 0));//убираем ненужный темно-синий цвет, эта тень мне показалась не красивой.
        texture.loadFromImage(image);//закидываем наше изображение в текстуру
        TankTowerSprite.setTexture(texture);//заливаем спрайт текстурой
        TankSprite.setTexture(texture);
        TankTowerSprite.setTextureRect(IntRect(46, 0, 22, 42));
        TankSprite.setTextureRect(IntRect(0, 0, 46, 42));
        TankSprite.setOrigin(46 / 2, 42 / 2);
        // в зависимости от того, куда смотрел танк при смерти изменяем направление куда смотрит корпус танка
        switch (TankDir) {
        case 0:
            TankTowerSprite.setRotation(270);
            TankSprite.setRotation(270);
            break;
        case 1:
            TankTowerSprite.setRotation(90);
            TankSprite.setRotation(90);
            break;
        case 2:
            TankTowerSprite.setRotation(0);
            TankSprite.setRotation(0);
            break;
        case 3:
            TankTowerSprite.setRotation(180);
            TankSprite.setRotation(180);
            break;
        }
        //конец изменения направления
        TankSprite.rotate(10);//немножечко меняем угол копруса танка для красоты
        TankTowerSprite.setOrigin(22 / 2, 42 / 2);//меняем центр спрайта башни танка
        TankSprite.setOrigin(46 / 2, 42 / 2);//меняем центр корпуса танка
        x = x + 23;//меняем координаты танка соотв центру, чтобы корпус был на месте смерти танка
        y = y + 21;//меняем коориднаты танка соотв центру, чтобы корпус был на месте смерти танка
        TankTowerSprite.setPosition(x, y);//задаем начальную позицию башни
        TankSprite.setPosition(TankX + 23, TankY + 21);//позиция корпуса танка
        hitclock = new Clock();//время для откидывания башни
        DX = rand() % 200;//случайное значение для дальности полёта танка  по иксу
        DX = DX - 100;
        DY = rand() % 200;//случайное значение для дальности полёта танка  по игреку
        DY = DY - 100;
        DR = rand() % 360;//случайное итоговое направление , куда смотрит башня(башня крутится вокруг своей оси при анимации отлёта от танка)
        DR = DR - 180;
    }

    void TankDestroy::Update() {
        recling();
        TankTowerSprite.setPosition(x, y);//меняем позицию башни в зависимости от выщитанных при откидывании x y
    }
    void TankDestroy::recling() {//откидывание башни танка
        if (hit == true) {
            Ttime = hitclock->getElapsedTime().asMicroseconds();
            Ttime = Ttime / 1000;
            TankTowerSprite.rotate((DR / 500) * Ttime / 1);
            hitclock->restart();
            //башня не может лететь в направлении откуда прилетела пуля, поэтому если случайное откидывание ведёт в том направлении, оно умножается на -1, то есть меняется на противоположное
            if (BulletDir == 0) {//вправо
                if (DX < 0) {
                    DX = DX * (-1);
                }
            }
            if (BulletDir == 1) {//влево
                if (DX > 0) {
                    DX = DX * (-1);
                }
            }
            if (BulletDir == 2) {//вниз
                if (DY < 0) {
                    DY = DY * (-1);
                }
            }
            if (BulletDir == 3) {//вверх
                if (DY > 0) {
                    DY = DY * (-1);
                }
            }
            //конец смены направления
            x = x + (DX / 500) * Ttime;//изменение x координаты башни в зависимости от прошедшего времени
            y = y + (DY / 500) * Ttime;//изменение y координаты башни в зависимости от прошедшего времени
            hitdistance = hitdistance + Ttime;
            //т.к. у спрайта есть центр, то считаем в обе стороны при взаимодействии с картой x-21 и x+21 от центра и тоже самое по y чтобы охватить весь спрайт башни
            for (int i = y / 25; i < (y + 21) / 25; i++) {//взаимодействие с картой, если башня встречает стену, то уничтожает её, если встречает лаву, то уничтожается(не выводится изображение)
                for (int j = x / 25; j < (x + 21) / 25; j++)
                {
                    if ((i < 36 && j < 36) && (i >= 0 && j >= 0)) {
                        if (GMap->getTileMap(i, j) == 's')//если наш квадратик соответствует символу 0 (стена), то проверяем "направление скорости" персонажа:
                        {
                            GMap->setTileMap(i, j, ' ');
                        }
                        if (GMap->getTileMap(i, j) == '0')//если наш квадратик соответствует символу 0 (стена), то проверяем "направление скорости" персонажа:
                        {
                            setTowerLife(false);
                        }
                    }
                }
            }
            for (int i = y / 25; i < (y - 21) / 25; i++) {//взаимодействие с картой, если башня встречает стену, то уничтожает её, если встречает лаву, то уничтожается(не выводится изображение)
                for (int j = x / 25; j < (x - 21) / 25; j++)
                {
                    if ((i < 36 && j < 36) && (i >= 0 && j >= 0)) {
                        if (GMap->getTileMap(i, j) == 's')//если наш квадратик соответствует символу 0 (стена), то проверяем "направление скорости" персонажа:
                        {
                            GMap->setTileMap(i, j, ' ');
                        }
                        if (GMap->getTileMap(i, j) == '0')//если наш квадратик соответствует символу 0 (стена), то проверяем "направление скорости" персонажа:
                        {
                            setTowerLife(false);
                        }
                    }
                }
            }
            if (hitdistance >= 500) {//если пройдена дистанция, то заканчиваем откидывание башни
                hitdistance = 0;
                hit = false;
                delete hitclock;
                hitclock = NULL;
            }
        }
    }
    bool TankDestroy::getTowerLife() {
        return TowerLife;
    }
    void TankDestroy::setTowerLife(bool L) {
        TowerLife = L;
    }
    void TankDestroy::Draw(RenderWindow* window) {
        if (TowerLife !=false) {// не отрисовуем башню если та столкнулась с лавой
            window->draw(TankTowerSprite);
        }
        window->draw(TankSprite);
    }