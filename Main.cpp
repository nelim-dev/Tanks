#include <SFML/Graphics.hpp>
#include <windows.h>
#include <stdlib.h>
#include <SFML/Audio.hpp>
#include "sstream"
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

int main()
{
    ShowWindow(GetConsoleWindow(), SW_HIDE);//скрывает консоль
    srand(time(NULL));
    Font* font = new Font();//класс задающий шрифт
    font->loadFromFile("timesnrcyrmt_bold.ttf");//загружаем шрифт из файла
    restart://метка для goto кнопки Restart
    RenderWindow* window = new RenderWindow(sf::VideoMode(900, 1010), "Tanks 20k22");//окно с игрой
    window->setPosition(sf::Vector2i(1920/2-450, 1080/2-1010/2));//задаем позицию (центр экрана для окна fhd)
    RestartButton* RButton = new RestartButton("RestartButton.png", window);
    TankDestroy* TD1 = NULL;//класс описывающий анимацию взрыва танка
    TankDestroy* TD2 = NULL;
    GameSound* GA1 = new GameSound("tankovyiy-vyistrel.ogg","tihiy-vzryiv-vdaleke.ogg","TankMoove.ogg","TankDie.ogg");//создание классов со звуками танка
    GameSound* GA2 = new GameSound("tankovyiy-vyistrel.ogg", "tihiy-vzryiv-vdaleke.ogg", "TankMoove.ogg", "TankDie.ogg");//создание классов со звуками танка
    Map * GameMap = new Map("map.png");//класс описывающий карту игры
    Player *p1 = new Player("танчик1.png", 25, 25, 46, 46, GameMap);//создаем объект p класса player,задаем "hero.png" как имя файла+расширение, далее координата Х,У, ширина, высота.
    Player *p2 = new Player("танчик2.png", 825, 825, 46, 46, GameMap);
    Bullet *b1 = NULL;//снаряд 1-го танка
    Bullet* b2 = NULL;//снаряд 2-го танка
    BulletBoom* Bboom1 =  NULL;//анимация взрыва снаряда
    BulletBoom* Bboom2 = NULL;
    PlayerInterface* PInterface1 = new PlayerInterface(font,1,10,900);//интерфейс игрока(полоска жизни с количеством жизней, перезарядка выстрела и надписи описывающие значение полосок и принадлежность к игроку)
    PlayerInterface* PInterface2 = new PlayerInterface(font,2,600-10,900);
    FacadeGame P1 = FacadeGame(p1,b1, Keyboard::W, Keyboard::S, Keyboard::A, Keyboard::D, Keyboard::LShift,PInterface1,GA1, Bboom1,"DestroyTankP1.png");//объект класса реализующий паттерн проектирования фасад, в котором задаются кнопки для управления танком игрока,  а также вызываются все нужные функции танка игрока для его обновления и взаимодействия с остальной игрой(движение танка , звуки его движения, выстрел и звуки выстрела, откидывание от столкновения с пулей, генерация разрушенного танка при его смерти)
    FacadeGame P2 = FacadeGame(p2, b2, Keyboard::Up, Keyboard::Down, Keyboard::Left, Keyboard::Right, Keyboard::RShift,PInterface2,GA2, Bboom2,"DestroyTankP2.png");
    GameMusic* Gmusic = new GameMusic("MainTheme.ogg","MusicTurnOff.png",window);//объекат класса описывающего фоновую музыку игры, который содержит музыку игры, а также кнопку для её отключения.
    GameDraw* GD = new GameDraw();//класс в котором происходит очистка от старых элементов игры, последующая отрисовка и непосредственный вывод на экран всех её элементов
    Clock clock;//часы по которым ориентируются действия игроков и пуль
    float time;//переменная описывающая пройденное время с прошлого цикла
    while (window->isOpen())    //пока окно с игрой открыто приложение не останавливается 
    {

        sf::Event event;
        while (window->pollEvent(event))//событие, при нажатии на крестик окно закрывается
        {
            if (event.type == sf::Event::Closed)
                window->close();
        }

        float time = clock.getElapsedTime().asMicroseconds();//получаем пройденное время с прошлого цикла
        //printf("time = %f \n ", time);
        time = time / 900;//делим время на любое значение чтобы отрегулировать скорость игры удобным для нас образом(при уменьшении числа делителя время в игре ускоряется, при увеличении замедляется)
        Gmusic->MusicTurnOffOrOn();//вызываем функцию класса описывающего музыку(если музыка была включена отключаем, если выключена включаем, меняем иконку соответственно)
            clock.restart();//начинается новый отсчет времени для цикла игры
            P1.PlayerManagment();//проверяем нажата ли одна из кнопок управления игрока
            P2.PlayerManagment();//проверяем нажата ли одна из кнопок управления игрока

            p1 = P1.PlayerUpdate(b2, p2, time);//обновляем игрока1
            p2 = P2.PlayerUpdate(b1, p1, time);//обновляем игрока2
            TD1 = P1.getTD();//проверяем появились ли обломки танка(иначе получаем NULL)
            TD2 = P2.getTD();

            b1 = P1.BulletUpdate(p2, time);//обновляем пулю игрока1
            b2 = P2.BulletUpdate(p1, time);//обновляем пулю игрока2
            Bboom1 = P1.getBulletBoom();//получаем указатель на анимацию взрыва пули(если он сейчас есть, иначе NULL)
            Bboom2 = P2.getBulletBoom();
            GD->Draw(p1, p2, b1, b2, GameMap, window,PInterface1,PInterface2,Gmusic,Bboom1,Bboom2,TD1,TD2,RButton);//вызываем функцию отрисовки игры от всех наших объектов
            if (p1 == NULL || p2 == NULL) {//если один из игроков мёртв
                if (RButton->getStatus() == true) {//если кнопка рестарт нажата
                    //удаляем все старые объекты
                    delete GD;
                    delete Gmusic;
                    delete PInterface1;
                    delete PInterface2;
                    delete p1;
                    delete p2;
                    delete GameMap;
                    delete GA2;
                    delete GA1;
                    delete RButton;
                    delete window;
                    //заканчиваем удалять
                    goto restart;//переходим к метке restart , где создаются новые объекты, карта игроки и т.д. , соответственно игра перезапускается
                }
            }
    }
    //если пользователь закрыл игру (нажал на красный крестик справа сверху, то игрока заканчивается , а объекты удаляются из памяти
    delete GD;
    delete Gmusic;
    delete PInterface1;
    delete PInterface2;
    delete p1;
    delete p2;
    delete GameMap;
    delete GA2;
    delete GA1;
    delete font;
    delete RButton;
    delete window;
    return 0;
}