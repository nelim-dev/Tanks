#pragma once
class GameMusic {
private:
    Clock musicClock;
    float time = 0;
    Music* music = new Music();
    Image image;//сфмл изображение
    Texture texture;//сфмл текстура
    Sprite sprite;//сфмл спрайт
    Window* window;
public:

    ~GameMusic();

    GameMusic(String M, String File, Window* W);

    void MusicTurnOffOrOn();//вкл/выкл музыку и соответственная смена картинки кнопки 

    Sprite getSprite();//спрайт на отрисовку
};
