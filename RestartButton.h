#pragma once
using namespace sf;
class RestartButton {
private:
    Image image;//сфмл изображение
    Texture texture;//сфмл текстура
    Sprite sprite;//сфмл спрайт
    Window* window = NULL;
public:
	RestartButton(String F, Window* window);
	bool getStatus();//проверка нажата ли кнопка
	Sprite getSprite();
};