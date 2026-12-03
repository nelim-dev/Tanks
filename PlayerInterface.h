#pragma once
class PlayerInterface {
private:
    String File; //файл с расширением
    Image image;//сфмл изображение
    Texture texture;//сфмл текстура
    Sprite sprite;//сфмл спрайт
    Font* font;
    Text* PlayerText;
    Text* LifeText;
    Text* Life;
    Text* BulletReloadText;
    Text* BulletText;
    int bulletclockMs;
    int TankLife;
    bool BulletLife;
    int x, y;//координаты общего интерфейса
public:
    ~PlayerInterface();
    PlayerInterface(Font* F, int PNumber, int X, int Y);

    void setBulletClock(int Bclockms);//часы для перезарядки

    void setBulletLife(bool BLife);//состояние пули(если существует , то нельзя запустить новую до уничтожения)

    void setTankLife(int Life);//здоровье танка для шкалы здоровья

    void PlayerUpdate();//обновление шкалы здоровья для игрока

    void BulletUpdate();//обновление шкалы перезядки для пули

    void Draw(RenderWindow* window);
};