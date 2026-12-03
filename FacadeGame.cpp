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

FacadeGame::~FacadeGame() {//деструктор класса
    //удаляет объекты, если они не успели удалится в ходе действия программы до её закрытия
        if (Bb != NULL) {
            delete Bb;
        }
        if (TD != NULL) {
            delete TD;
        }
    }
FacadeGame::FacadeGame(Player* pe, Bullet* be, Keyboard::Key key1e, Keyboard::Key key2e, Keyboard::Key key3e, Keyboard::Key key4e, Keyboard::Key key5e, PlayerInterface* Pinterface, GameSound* GA, BulletBoom* BB, String DFile)
    {

        DestroyFile = DFile;
        TD = NULL;
        Bb = BB;
        GameA = GA;
        p = pe;
        b = be;
        key1 = key1e;
        key2 = key2e;
        key3 = key3e;
        key4 = key4e;
        key5 = key5e;
        PInterface = Pinterface;
    }
    void FacadeGame::PlayerManagment() {//функция отвечающая за управление игроком
        if (p != NULL) {//если танк первого игрока существует
            if ((Keyboard::isKeyPressed(key1))) {
                p->setDir(3); p->setSpeed(0.1);//направление вниз, см выше

            }
            if (((Keyboard::isKeyPressed(key2)))) { //если нажата клавиша стрелка влево или англ буква А
                p->setDir(2); p->setSpeed(0.1);//направление вверх, см выше

            }
            if (((Keyboard::isKeyPressed(key3)))) {
                p->setDir(1); p->setSpeed(0.1);//dir =1 - направление вверх, speed =0.1 - скорость движения. Заметьте - время мы уже здесь ни на что не умножаем и нигде не используем каждый раз

            }
            if ((Keyboard::isKeyPressed(key4))) {
                p->setDir(0); p->setSpeed(0.1);//направление вправо, см выше

            }
            if ((Keyboard::isKeyPressed(key1)) || (Keyboard::isKeyPressed(key2)) || (Keyboard::isKeyPressed(key3)) || (Keyboard::isKeyPressed(key4))) {
                GameA->PlayTankMooveSound(true);
            }
            else {
                GameA->PlayTankMooveSound(false);
            }

            if ((Keyboard::isKeyPressed(key5))) {
                if (b == NULL && bulletclock.getElapsedTime().asSeconds() > 1) {//если старая пуля уже исчезла и прошла перезарядка
                    b = p->Fire("bullet.png");//создаем объект пулю
                    GameA->PlayShootSound();//звук выстрела
                    bulletclock.restart();//обновляем время выстрела
                }
            }
        }
    }

    Bullet* FacadeGame::BulletUpdate(Player* Ep, float time) {
        if (Bb != NULL) {
            if (Bb->getTime() > 700) {//если с момента анимации взрыва прошло 700 миллисекунд, то удаляем объект анимации
                delete Bb;
                Bb = NULL;
            }
        }
        if (b != NULL) {//когда пуля еще существует
            if (b->getLife() == false) {//перед тем как удалится вызывается анимация взрыва
                if (Bb == NULL) {
                    Bb = new BulletBoom(b->getX(), b->getY(), "Boom.png", 50, 50);// анимация взрыва
                }
                GameA->PlayHitSound();//звук взрыва
                delete b;//удаляем пулю
                b = NULL;//удаляем указатель на пулю
            }
        }

        if (b != NULL) {
            b->update(time);//обновление пули
        }
        if ((b != NULL) & (Ep != NULL)) {
            b->setPx(Ep->getX());//пуля получает коориднаты вражеского игрока
            b->setPy(Ep->getY());//пуля получает коориднаты вражеского игрока
        }
        if (b == NULL) {
            PInterface->setBulletLife(true);
        }
        else {
            PInterface->setBulletLife(false);
        }
        PInterface->setBulletClock(bulletclock.getElapsedTime().asMilliseconds());//смотрим скольк прошло времени с момента начала перезардяки(нужно для заполнения шкалы перезарядки)
        PInterface->BulletUpdate();//обновляем шкалу заполнения пули
        return b;//возвращаем указатель на обновленную пулю
    }

    BulletBoom* FacadeGame::getBulletBoom() {
        if (Bb != NULL) {
            Bb->BoomUpdate();//обновление взрыв
        }

        return Bb;//вовзращаем указатель на взрыва(если его нет существует то NULL)
    }

    Player* FacadeGame::PlayerUpdate(Bullet* Eb, Player* Ep, float time) {//функция обновляющая игрока
        if (p != NULL) {
            if (Eb != NULL) {
                if (Eb->getHit() == true) {//если пуля попала в игрока
                    if (p->getLife() == 1) {//если у него оставалась 1 жизнь, то до его удаления появляется объект останков танка

                        TD = new TankDestroy(p->getX(), p->getY(), Eb->getDir(), DestroyFile, p->getGMap(), p->getDir(), Eb->getDir());//остатки разрушенного танка, корпус и башня
                    }
                    p->interactionWithBullet(Eb);//реакция танка на взаимодействие с пулей
                }
            }
            p->update(time);//обновление танка
            int Strack = 0;
            Strack = prevLife + p->getLife();
            prevLife = p->getLife();
            PInterface->setTankLife(p->getLife());//обновление полоски здоровья
            PInterface->PlayerUpdate();//обновление полоски здоровья
        }
        if (p != NULL) {
            if (p->getLife() <= 0) {//удаление танка если у него 0 жизней и отключение его звуков
                GameA->PlayTankMooveSound(false);
                GameA->PlayTankDestroySound();
                delete p;
                p = NULL;
            }
        }

        if ((p != NULL) & (Ep != NULL)) {//получение танком координат вражеского
            p->setPx(Ep->getX());
            p->setPy(Ep->getY());
        }

        if (TD != NULL) {
            TD->Update();//обновление остатков танка 
        }
        return p;//возврат обновлённого объекта игрока
    }
    TankDestroy* FacadeGame::getTD() {
        return TD;
    }
