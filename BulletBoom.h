#pragma once
class BulletBoom {
private:
    float x, y, w, h;
    String File; //файл с расширением
    Image image;//сфмл изображение
    Texture texture;//сфмл текстура
    Sprite sprite;//сфмл спрайт
    Clock* boomClock = NULL;//время для анимации 
    int time = 0;
public:

    ~BulletBoom();
    BulletBoom(float BX, float BY, String F, float BW, float BH);

    int getTime();//возвращает пройденное время, необходиме для удаление объекта анимации по её окончанию

    void BoomUpdate();//обновление взрыва(для анимации)
    Sprite getSprite();//возвращение спрайта для отрисовки
};