#pragma once

class Player { // класс Игрока
private:
    float speed, CurrentFrame = 0;//скорость, текущий кадр
    float x, y, w, h, dx, dy = 0; //координаты игрока х и у, высота ширина, ускорение (по х и по у), сама скорость
    float px, py;//координаты x и y вражеского танка
    float bx, by, bw, bh;//координаты x и y вражеского снаряда, а также ширини и высота пули
    int life = 10;//жизни танка
    int recliningdir = 4;//угол отбрасывания
    bool hit = false;//откидывается ли сейчас
    Clock* hitclock;//время для аниамции откидывания
    float Rtime = 0;//переменная прошедшего времени откидывания
    float hitdistance = 0;//расстояние откидывания
    Map* GMap;//указатель на карту
    String File; //файл с расширением
    Image image;//сфмл изображение
    Texture texture;//сфмл текстура
    Sprite sprite;//сфмл спрайт
    int dir = 0; //направление (direction) движения игрока
public:

    ~Player();

    Player(String F, float X, float Y, float W, float H, Map* GameMap);

    Map* getGMap();

    float getX();

    float getY();

    void setPx(float ppx);

    void setPy(float ppy);

    void setSpeed(float s);

    void setDir(int d);

    Sprite getSprite();

    Bullet* Fire(String BT);// создает объект пулю

    void update(float time);//обновление танка

    //функция показывает анимация отталкивания танка от столкновения с пулей растянутое во времени
    void recling();//отбрасывание танка 

    void interactionWithBullet(Bullet* b);//взаимодействие с пулей

    void interactionWithPlayer();//взаимодействие с другим танком

    void interactionWithMap();//взаимодействие с картой
    void setLife(int l);
    int getLife();
    int getDir();
};
