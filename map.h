#pragma once

using namespace sf;
const int HEIGHT_MAP = 36;//размер карты высота
const int WIDTH_MAP = 36;//размер карты ширина

using namespace sf;
class Map {
private:
    sf::String TileMap[HEIGHT_MAP][WIDTH_MAP];//строки, которые символами описывают карту( стены, дороги, лаву)
    Image map_image;//объект изображения для карты
    Texture map;//текстура карты
    Sprite s_map;//создаём спрайт для карты
    String File; //файл с расширением
public:
    Map(String MF);

    void setTileMap(int i, int j, char CH);

    sf::String getTileMap(int i, int j);
   
    void setPosition(int j, int i);
    void setTextureRect(int a, int b, int c, int d);
    Sprite getS_Map();
};