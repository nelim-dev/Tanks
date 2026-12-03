#pragma once

class GameDraw {
private:
public:
    GameDraw();
    void Draw(Player* p1, Player* p2, Bullet* b1, Bullet* b2, Map* GameMap, RenderWindow* window, PlayerInterface* PInterface1, PlayerInterface* PInterface2, GameMusic* GMusic, BulletBoom* Bboom1, BulletBoom* Bboom2, TankDestroy* TD1, TankDestroy* TD2, RestartButton* RButton);//отрисовка карты и её вывод на экран
};