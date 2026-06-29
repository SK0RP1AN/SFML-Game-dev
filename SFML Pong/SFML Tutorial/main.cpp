#include <SFML/Graphics.hpp>
#include <iostream>

enum GameStat {
    Menu,
    Playing,
    Over
};

int main()
{
    sf::Font font("fonts/Sterion.ttf");
    sf::Texture background("assets/BG.png", false, sf::IntRect({ 0,0 }, { 800,600 }));
    sf::Sprite Backsprite(background);


    sf::Text Press(font);
    Press.setString("Press space to start");
    Press.setCharacterSize(50);
    Press.setPosition(sf::Vector2f(200.f, 300.f));
    Press.setFillColor(sf::Color::White);

    sf::Texture BallT("assets/b3.png");
    //sf::Sprite BallS(BallT);

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "game.exe!");
    sf::RectangleShape paddle(sf::Vector2f(20.f, 100.f));
    paddle.setFillColor(sf::Color::White);
    paddle.setPosition(sf::Vector2f(50.f, 200.f));


    sf::RectangleShape Wall(sf::Vector2f(20.f, 600.f));
    Wall.setPosition((sf::Vector2f(780.f, 0.f)));

    sf::CircleShape Ball(10.f);
    //Ball.setFillColor(sf::Color::Cyan);
    Ball.setPosition(sf::Vector2f(50.f, 50.f));

    Ball.setTexture(&BallT);

    int user_score = 0;

    sf::Text text(font);

    float BallVelocityX = 0.23;
    float BallVelocityY = 0.23;

    GameStat state = Menu;


    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
            
            
            window.clear();
        
         if (state == Menu) {
            window.draw(Backsprite);
            window.draw(Press);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
                state = Playing;
            }
        }
        
        if (state == Playing) {
            float X = Ball.getPosition().x;
            float Y = Ball.getPosition().y;

            float Px = paddle.getPosition().x;
            float Py = paddle.getPosition().y;

            sf::Text score(font);
            score.setString("SCORE :" + std::to_string(user_score));
            score.setCharacterSize(30);
            score.setFillColor(sf::Color::Blue);
            score.setPosition(sf::Vector2f(580.f, 30.f));



            if (Y <= 20 || Y >= 580) {
                BallVelocityY *= -1;
            }
            if (X >= 760) {
                BallVelocityX *= -1;
            }

            if (X <= Px + 20.f &&
                X + 20.f >= Px &&
                Y <= Py + 100.f &&
                Y + 20.f >= Py) {
                BallVelocityX *= -1;
                BallVelocityY *= -1;

                Ball.move(sf::Vector2f(2.f, 0.f));
                BallVelocityX *= 1.05;
                BallVelocityY *= 1.05;
                user_score++;

            }
            if (X <= 0) {
                text.setString("GAME OVER");
                text.setPosition(sf::Vector2f(300.f, 300.f));
                text.setCharacterSize(60);
                text.setFillColor(sf::Color::Red);
                state = Over;

            }


            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
                paddle.move(sf::Vector2f(0.f, -0.25f));
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
                paddle.move(sf::Vector2f(0.f, +0.25f));
            }
            if (Py <= 0) {
                //paddle.move(sf::Vector2f(50.f,0.f)) ;
                paddle.move(sf::Vector2f(0.f, +0.25f));;
            }

            if (Py >= 500) {
                //paddle.move(sf::Vector2f(50.f,500.f));
                paddle.move(sf::Vector2f(0.f, -0.25f));

        
            
            }
            Ball.move(sf::Vector2f(BallVelocityX, BallVelocityY));
            window.draw(Backsprite);
            window.draw(paddle);
            window.draw(Wall);
            window.draw(Ball);
            window.draw(score);
        }


         if (state == Over) {
                sf::Text OverScreen(font);
                OverScreen.setString("FINAL SCORE: " + std::to_string(user_score));
                OverScreen.setPosition(sf::Vector2f(300.f, 100.f));
                OverScreen.setCharacterSize(50);

                sf::Text continue_s(font);
                continue_s.setString("Press ENTER to continue or Q to exit");
                continue_s.setPosition(sf::Vector2f(50.f, 400.f));
                continue_s.setCharacterSize(50);

                window.draw(OverScreen);
                window.draw(continue_s);
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
                    Ball.setPosition(sf::Vector2f(50.f, 50.f));
                    paddle.setPosition(sf::Vector2f(50.f, 200.f));
                    BallVelocityX =0.23;
                    BallVelocityY = 0.23;
                    user_score = 0 ;
                    state = Menu;
                    
                }
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) {
                    window.close();
                }

            }


            window.display();
        
    }


   }
