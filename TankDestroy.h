#pragma once

class TankDestroy {
private:
    float x = -1;//начальная координата x башни
    float y = -1;//начальная координата y башни
    int recliningdir = -1;//направление, куда башня не может отлетать
    String File;
    Image image;//сфмл изображение
    Texture texture;//сфмл текстура
    Sprite TankTowerSprite;
    Clock* hitclock;//время отлёта башни танка
    float Ttime = 0;
    Sprite TankSprite;//сфмл спрайт
    float hitdistance = 0;//дистанция отлёта башни танка
    bool TowerLife = true;//отображается или нет башня танка
    Map* GMap = NULL;
    float TankX;//координата X корпуса
    float TankY;//координата y корпуса
    bool hit;//для контролирования отлёта башни
    int TankDir;//направление куда смотрел танк
    int BulletDir;//направление куда смотрела пуля при влёте в танк
    float DX;//координата x башни
    float DY;//координата y башни
    float DR;//угол, на который будет повёрнута башни вокруг своей оси
public:

    ~TankDestroy();

    TankDestroy(float PX, float PY, int DIR, String F, Map* GameMap, int TDir, int BDir);

    void Update();//обновление положения башни
    void recling();//откидывание башни
    bool getTowerLife();
    void setTowerLife(bool L);
    void Draw(RenderWindow* window);//отрисовка корпуса танка и башни
};