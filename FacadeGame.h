#pragma once

class FacadeGame {
private:
    int prevLife = 10;
    Player* p;//танк
    Bullet* b;//пуля танка
    PlayerInterface* PInterface;//интерфейс танка(полоса здоровья, перезарядка)
    Clock bulletclock;//чаасы для перезарядки
    GameSound* GameA = NULL;//звуки танка
    Keyboard::Key key1;//клавиши управления
    Keyboard::Key key2;//клавиши управления
    Keyboard::Key key3;//клавиши управления
    Keyboard::Key key4;//клавиши управления
    Keyboard::Key key5;//клавиша выстрела
    BulletBoom* Bb;//анимация взрыва пули
    TankDestroy* TD = NULL;//обломки танка
    String DestroyFile;//имя файла с картинкой для обломков танка
public:

    ~FacadeGame();
    FacadeGame(Player* pe, Bullet* be, Keyboard::Key key1e, Keyboard::Key key2e, Keyboard::Key key3e, Keyboard::Key key4e, Keyboard::Key key5e, PlayerInterface* Pinterface, GameSound* GA, BulletBoom* BB, String DFile);
    void PlayerManagment();//управление танком

    Bullet* BulletUpdate(Player* Ep, float time);

    BulletBoom* getBulletBoom();

    Player* PlayerUpdate(Bullet* Eb, Player* Ep, float time);
    TankDestroy* getTD();
};