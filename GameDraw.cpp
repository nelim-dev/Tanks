#include <SFML/Graphics.hpp>
#include <windows.h>
#include <stdlib.h>
#include <SFML/Audio.hpp>
#include"sstream"
#include "map.h"
#include "Bullet.h"
#include "BulletBoom.h"
#include "Player.h"
#include "PlayerInterface.h"
#include "GameSound.h"
#include "GameMusic.h"
#include "TankDestroy.h"
#include "FacadeGame.h"
#include "RestartButton.h"
#include "GameDraw.h"


GameDraw::GameDraw() {};
    void GameDraw::Draw(Player* p1, Player* p2, Bullet* b1, Bullet* b2, Map* GameMap, RenderWindow* window, PlayerInterface* PInterface1, PlayerInterface* PInterface2, GameMusic* GMusic, BulletBoom* Bboom1, BulletBoom* Bboom2, TankDestroy* TD1, TankDestroy* TD2, RestartButton* RButton) {
        window->clear();
        for (int i = 0; i < HEIGHT_MAP; i++) {
            for (int j = 0; j < WIDTH_MAP; j++)
            {
                if (GameMap->getTileMap(i, j) == 's') {
                    GameMap->setTextureRect(0, 0, 25, 25);
                    /* s_map.setTextureRect(IntRect(0, 0, 25, 25));*/ //если встретили символ s, то выбираем 1й квадратик
                }
                if ((GameMap->getTileMap(i, j) == '0')) {
                    GameMap->setTextureRect(25, 0, 25, 25);
                    /* s_map.setTextureRect(IntRect(25, 0, 25, 25));*///если встретили символ 0, то выбираем 2й квадратик
                }

                if (GameMap->getTileMap(i, j) != ' ') {//если символ пробел, то ничего не рисуем(т.к. у нас фон всё равноч черный)
                    //GameMap->setTextureRect(75, 0, 25, 25);
                    /*s_map.setTextureRect(IntRect(75, 0, 25, 25));*/ //если встретили символ пробел, то рисуем 1й квадратик
                    GameMap->setPosition(j * 25, i * 25);//по сути раскидывает квадратики, превращая в карту. то есть задает каждому из них позицию. если убрать, то вся карта нарисуется в одном квадрате 25*25 и мы увидим один квадрат
                    window->draw(GameMap->getS_Map());//рисуем квадратики на экран
                }

            }
        }//отрисовка карты
        if (TD1 != NULL) {
            TD1->Draw(window);
        }
        if (TD2 != NULL) {
            TD2->Draw(window);
        }
        if (p1 != NULL) {
            window->draw(p1->getSprite());
        }
        if (p2 != NULL) {
            window->draw(p2->getSprite());
        }
        if (b1 != NULL) {
            window->draw(b1->getSprite());
        }
        if (b2 != NULL) {
            window->draw(b2->getSprite());
        }
        PInterface1->Draw(window);
        PInterface2->Draw(window);
        window->draw(GMusic->getSprite());
        if (Bboom1 != NULL) {
            window->draw(Bboom1->getSprite());
        }
        if (Bboom2 != NULL) {
            window->draw(Bboom2->getSprite());
        }
        if (p1 == NULL || p2 == NULL) {
            window->draw(RButton->getSprite());
        }
        window->display();//вывод на экран

    }