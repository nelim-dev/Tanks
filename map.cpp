#include <SFML/Graphics.hpp>
#include <windows.h>
#include <stdlib.h>
#include <SFML/Audio.hpp>
#include"sstream"
#include "map.h"
using namespace sf;

Map::Map(String MF) {
    File = MF;//имя файла+расширение
    map_image.loadFromFile("images/" + File);//загружаем файл для карты

    map.loadFromImage(map_image);//заряжаем текстуру картинкой

    s_map.setTexture(map);//заливаем текстуру спрайтом
    //генерация карты
    for (int i = 0; i < 36; i++) {
        for (int j = 0; j < 36; j++) {
            if (i == 0 || i == 35 || j == 0 || j == 35) {//стена лавы вокруг карты
                TileMap[i][j] = '0';
            }
            else {
                int r = rand() % 18;//рандомная генерация стен
                if ((TileMap[i][j - 1] == "s" || TileMap[i - 1][j] == "s") && r < 6) {//если рядом есть стены, то есть дополнительный шанс генерации стены(нужно чтобы стены стояли более кучно)
                    TileMap[i][j] = 's';
                }
                else {
                    if (r == 1) {//если выпало число 1 ставим стену
                        TileMap[i][j] = 's';
                    }
                    else {//иначе пустота(дорога)
                        TileMap[i][j] = ' ';
                    }
                }
            }

        }
    }
    for (int i = 0; i < 36; i++) {//создание свободной области спавна для танков
        for (int j = 0; j < 36; j++) {
            if (((i > 0 && i < 6) && (j > 0 && j < 6)) || ((i > 29 && i < 35) && (j > 29 && j < 35))) {
                TileMap[i][j] = ' ';
            }
        }
    }
}

void Map::setTileMap(int i, int j, char CH) {//нужна для изменения карты(например пуля уничтожила стену)
    TileMap[i][j] = CH;
}

sf::String Map::getTileMap(int i, int j) {
    return TileMap[i][j];
}
void Map::setPosition(int j, int i) {
    s_map.setPosition(j, i);
}
void Map::setTextureRect(int a, int b, int c, int d) {
    s_map.setTextureRect(IntRect(a, b, c, d));
}
Sprite Map::getS_Map() {
    return s_map;
}