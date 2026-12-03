#include <SFML/Graphics.hpp>
#include <windows.h>
#include <stdlib.h>
#include <SFML/Audio.hpp>
#include"sstream"
#include "map.h"
#include "Bullet.h"
#include "BulletBoom.h"
#include "Player.h"

    Player::~Player() {
        if (hitclock != NULL) {
            delete hitclock;
        }
    }

    Player::Player(String F, float X, float Y, float W, float H, Map* GameMap) {
        speed = 0;
        GMap = GameMap;
        File = F;//имя файла+расширение
        w = W; h = H;//высота и ширина
        image.loadFromFile("images/" + File);//запихиваем в image наше изображение вместо File мы передадим то, что пропишем при создании объекта.
        image.createMaskFromColor(Color(0, 0, 0));//убираем ненужный темно-синий цвет, эта тень мне показалась не красивой.
        texture.loadFromImage(image);//закидываем наше изображение в текстуру
        sprite.setTexture(texture);//заливаем спрайт текстурой
        x = X; y = Y;//координата появления спрайта
        sprite.setTextureRect(IntRect(0, 0, w, h)); //Задаем спрайту один прямоугольник для вывода одного льва, а не кучи львов сразу. IntRect - приведение типов
        bx = by = bw = bh = 0;
    }

    Map* Player::getGMap() {
        return GMap;
    }

    float Player::getX() {
        return x;
    }

    float Player::getY() {
        return y;
    }

    void Player::setPx(float ppx) {
        px = ppx;
    }

    void Player::setPy(float ppy) {
        py = ppy;
    }

    void Player::setSpeed(float s) {
        speed = s;
    }

    void Player::setDir(int d) {
        dir = d;
    }

    Sprite Player::getSprite() {
        return sprite;
    }

    Bullet* Player::Fire(String BT) {
        Bullet* b = new Bullet(BT, x, y, dir, w, h, GMap);//создание объекта пули, передаёт заранее сделанный пустой указатель на пулю, координаты x и y пули, направление полёта, ширину и высоту и карту игры.
        return b;
    }

    void Player::update(float time) //функция "оживления" объекта класса. update - обновление. принимает в себя время SFML , вследствие чего работает бесконечно, давая персонажу движение.
    {
        if (hit == false) {
            dx = 0;
            if (speed > 0) { CurrentFrame += 0.005 * time; }//в зависимости от пройденного времени переходим к слеудющему кадру
            if (CurrentFrame > 2) CurrentFrame -= 2;//возвращаемся к 0 кадру для замкнутой анимации
            switch (dir)//реализуем поведение в зависимости от направления. (каждая цифра соответствует направлению)
            {
            case 0://вправо
                dx = speed;
                dy = 0;
                sprite.setTextureRect(IntRect(0, 46 + 46 * int(CurrentFrame), 46, 46));
                break;//по иксу задаем положительную скорость, по игреку зануляем. получаем, что персонаж идет только вправо
            case 1://влево
                dx = -speed;
                dy = 0;
                sprite.setTextureRect(IntRect(46, 46 + 46 * int(CurrentFrame), 46, 46));
                break;//по иксу задаем отрицательную скорость, по игреку зануляем. получается, что персонаж идет только влево
            case 2: //вниз
                dx = 0;
                dy = speed;
                sprite.setTextureRect(IntRect(46 * int(CurrentFrame), 0, 46, 46));
                break;//по иксу задаем нулевое значение, по игреку положительное. получается, что персонаж идет только вниз
            case 3://вверх
                dx = 0;
                dy = -speed;
                sprite.setTextureRect(IntRect(92 + 46 * int(CurrentFrame), 0, 46, 46));
                break;//по иксу задаем нулевое значение, по игреку отрицательное. получается, что персонаж идет только вверх
            }

            x += dx * time;//то движение из прошлого урока. наше ускорение на время получаем смещение координат и как следствие движение
            y += dy * time;//аналогично по игреку
        }
        speed = 0;//зануляем скорость, чтобы персонаж остановился,а не двигался без остановки
        recling();//проверяем на откидывание
        interactionWithMap();//взаимодействие с картой
        interactionWithPlayer();//взаимодействие с игроком
        sprite.setPosition(x, y); //выводим спрайт в позицию x y , посередине. бесконечно выводим в этой функции, иначе бы наш спрайт стоял на месте.
    }

    //функция показывает анимация отталкивания танка от столкновения с пулей растянутое во времени
    void Player::recling() {
        if (hit == true) {

            Rtime = hitclock->getElapsedTime().asMicroseconds();
            Rtime = Rtime / 1000;
            hitclock->restart();
            if (recliningdir == 0) {
                x = x + Rtime * 0.8;
                hitdistance = hitdistance + Rtime;
            }
            if (recliningdir == 1) {
                x = x - Rtime * 0.8;
                hitdistance = hitdistance + Rtime;
            }
            if (recliningdir == 2) {
                y = y + Rtime * 0.8;
                hitdistance = hitdistance + Rtime;
            }
            if (recliningdir == 3) {
                y = y - Rtime * 0.8;
                hitdistance = hitdistance + Rtime;
            }
            for (int i = y / 25; i < (y + h) / 25; i++) {//проходимся по тайликам, контактирующим с игроком, то есть по всем квадратикам размера 32*32, которые мы окрашивали в 9 уроке. про условия читайте ниже.
                for (int j = x / 25; j < (x + w) / 25; j++)//икс делим на 32, тем самым получаем левый квадратик, с которым персонаж соприкасается. (он ведь больше размера 32*32, поэтому может одновременно стоять на нескольких квадратах). А j<(x + w) / 32 - условие ограничения координат по иксу. то есть координата самого правого квадрата, который соприкасается с персонажем. таким образом идем в цикле слева направо по иксу, проходя по от левого квадрата (соприкасающегося с героем), до правого квадрата (соприкасающегося с героем)
                {
                    if ((i < 36 && j < 36) && (i >= 0 && j >= 0)) {
                        if (GMap->getTileMap(i, j) == 's')//если наш квадратик соответствует символу 0 (стена), то проверяем "направление скорости" персонажа:
                        {
                            GMap->setTileMap(i, j, ' ');
                        }
                        if (GMap->getTileMap(i, j) == '0')//если наш квадратик соответствует символу 0 (стена), то проверяем "направление скорости" персонажа:
                        {
                            setLife(-10);
                        }
                    }
                }
            }
            if (hitdistance >= 81.25) {//если танк отлетел на необходиме расстояние, перестаём его двигать, удаляем часы, переводим hit в положение false чтобы функция перестала работать до следующего попадания снаряда
                hit = false;
                hitdistance = 0;
                delete hitclock;
                hitclock = NULL;
            }
        }
    }

    void Player::interactionWithBullet(Bullet* b) {//если пуля попала в танк, то
        recliningdir = b->getDir();//в зависимости от направления полёта пули задаём направление откидывания танка
        hitclock = new Clock();//часы для времени начала откидывания
        hit = true;//меняем hit на true чтобы начал работать процесс откидывания танка в ф-ции update, а также чтобы танк не мог двигатся пока он отбрасывается
        setLife(-1);//убавляем жизни танка
    }

    void Player::interactionWithPlayer() {//взаимодействие танков игроков между собой при столкновении
        if (((x <= px && x + w > px) || (x < px + w && x > px)) && ((y <= py && y + h > py) || (y > py && y < py + h))) {//проверка на соприкосновение прямоугольников танков игроков
           //в зависимости от направления танк каждый раз откидывается на место перед непосредственным танком противника, благодаря этому всё выглядит как буд-то танки не движутся
            if (dx < 0)//влево
            {
                x = px + w;
            }
            if (dy < 0)//вверх
            {
                y = py + h;
            }
            if (dy > 0)//вниз
            {
                y = py - h;
            }
            if (dx > 0) {
                x = px - w;//вправо
            }
        }
    }

    void Player::interactionWithMap()//ф-ция взаимодействия с картой
    {

        if (dx < 0)
        {
            for (int i = y / 25; i < (y + h) / 25; i++) {
                for (int j = x / 25; j < (x + w) / 25; j++)
                {
                    if (GMap->getTileMap(i, j) == 's')//если наш квадратик соответствует символу s (стена), то откидываем персонажа назад в соотв направлении, что создаёт ощущение неподвижности(т.к. это всегда происходит до отрисовки)
                    {

                        x = j * 25 + 25;

                    }
                    if (GMap->getTileMap(i, j) == '0')//если наш квадратик соответствует символу 0 (стены лавы), то задаем жизни -10, что убивает танк
                    {
                        setLife(-10);
                    }
                }
            }
        }

        if (dy < 0)
        {
            for (int i = y / 25; i < (y + h) / 25; i++) {
                for (int j = x / 25; j < (x + w) / 25; j++)
                {
                    if (GMap->getTileMap(i, j) == 's')//если наш квадратик соответствует символу s (стена), то откидываем персонажа назад в соотв направлении, что создаёт ощущение неподвижности(т.к. это всегда происходит до отрисовки)
                    {

                        y = i * 25 + 25;

                    }
                    if (GMap->getTileMap(i, j) == '0')//если наш квадратик соответствует символу 0 (стены лавы), то задаем жизни -10, что убивает танк
                    {
                        setLife(-10);
                    }
                }
            }
        }
        if (dy > 0)
        {
            for (int i = y / 25; i < (y + h) / 25; i++) {
                for (int j = x / 25; j < (x + w) / 25; j++)
                {
                    if (GMap->getTileMap(i, j) == 's')//если наш квадратик соответствует символу s (стена), то откидываем персонажа назад в соотв направлении, что создаёт ощущение неподвижности(т.к. это всегда происходит до отрисовки)
                    {

                        y = i * 25 - h;

                    }
                    if (GMap->getTileMap(i, j) == '0')//если наш квадратик соответствует символу 0 (стены лавы), то задаем жизни -10, что убивает танк
                    {
                        setLife(-10);
                    }
                }
            }
        }

        if (dx > 0) {
            for (int i = y / 25; i < (y + h) / 25; i++) {
                for (int j = x / 25; j < (x + w) / 25; j++)
                {
                    if (GMap->getTileMap(i, j) == 's')//если наш квадратик соответствует символу s (стена), то откидываем персонажа назад в соотв направлении, что создаёт ощущение неподвижности(т.к. это всегда происходит до отрисовки)
                    {

                        x = j * 25 - w;

                    }
                    if (GMap->getTileMap(i, j) == '0')//если наш квадратик соответствует символу 0 (стены лавы), то задаем жизни -10, что убивает танк
                    {
                        setLife(-10);
                    }
                }
            }
        }
    }
    void Player::setLife(int l) {
        life = life + l;
    }
    int Player::getLife() {
        return life;
    }
    int Player::getDir() {
        return dir;
    }
