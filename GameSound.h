#pragma once

class GameSound {
private:
    SoundBuffer BShoot;
    Sound* BulletShootSound;
    SoundBuffer HitS;
    Sound* HitSound = NULL;
    SoundBuffer MooveS;
    Sound* TMooveSound = NULL;
    SoundBuffer TDS;
    Sound* TDSound = NULL;
public:

    ~GameSound();

    GameSound(String A1, String A2, String A3, String A5);

    void PlayShootSound();

    void PlayHitSound();
    void PlayTankMooveSound(bool Move);
    void PlayTankDestroySound();

};