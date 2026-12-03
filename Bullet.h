#pragma once

using namespace sf;
class Player;

class Bullet {
private:
    float speed;//скорость пули
    float x, y, w, h, dx, dy = 0; //координаты пули х и у, высота и  ширина снаряда, ускорение (по х и по у), ширина и высота игрока
    float px, py, wt, ht;//координаты x и y вражеского танка, а также его ширина и высота
    bool life = true;//жизни
    bool hit = false;//есть ли попадание в игрока
    Map* GMap;//указатель на карту, для взаимодействия с ней
    //Player* ep = NULL;//указатель на вражеского игрока
    String File; //файл с расширением
    Image image;//сфмл изображение
    Texture texture;//сфмл текстура
    Sprite sprite;//сфмл спрайт
    int dir = 0; //направление (direction) движения игрока
public:


    Bullet(String BT, float xb, float yb, int dirb, float wtt, float htt, Map* GameMap);//конструктор класса
    void update(float time);//обновление пули
    void interactionWithPlayer();//взаимодействие с игроком
    void interactionWithMap();//взаимодействие с картой
    bool getHit();

    int getDir();
    float getX();
    float getY();
    float getW();
    float getH();
    void setPx(float ppx);

    void setPy(float ppy);
    Sprite getSprite();//возвращает спрайт для отрисовки

    void setLife();

    bool getLife();
};