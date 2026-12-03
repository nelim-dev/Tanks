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

GameSound::~GameSound() {
        delete BulletShootSound;
        delete HitSound;
        delete TMooveSound;
        delete TDSound;
    }

    GameSound::GameSound(String A1, String A2, String A3, String A5) {
        BShoot.loadFromFile(A1);
        HitS.loadFromFile(A2);
        MooveS.loadFromFile(A3);
        TDS.loadFromFile(A5);
        BulletShootSound = new Sound(BShoot);
        HitSound = new Sound(HitS);
        TMooveSound = new Sound(MooveS);
        TMooveSound->setVolume(30);
        TDSound = new Sound(TDS);
    }

    void GameSound::PlayShootSound() {
        BulletShootSound->play();
    }

    void GameSound::PlayHitSound() {
        HitSound->play();
    }
    void GameSound::PlayTankMooveSound(bool Move) {
        if (Move == false && TMooveSound->getStatus() == sf::Sound::Playing)
        {
            TMooveSound->stop();//
        }
        if (Move == true) {
            if (TMooveSound->getPlayingOffset() > seconds(4.7)) {//если звук почти подходит к концу
                TMooveSound->setPlayingOffset(sf::seconds(0.2));//перекидывает в начало звука(сделано чтобы звук казался более цельным, ибо сам звук не идально замкнут)
            }
            if (TMooveSound->getStatus() == sf::Sound::Playing) {//если звук не играет, а должен играть, то включаем, иначе не трогаем(иначе звук будет начинатся заново постоянно)
            }
            else {
                TMooveSound->play();
            }
        }

    }
    void GameSound::PlayTankDestroySound() {
        TDSound->play();
    }
