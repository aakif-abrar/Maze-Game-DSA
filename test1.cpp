#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <iostream>

class innit {
public:
    sf::RenderWindow* window;
    sf::Font font;
    sf::Text text;
    sf::Event e;
    sf::Texture playerTex, boardTex, playerRightTex, playerleftTex, playerdownTex, playerupTex;
    sf::Sprite board, player, playerRight, playerup, playerleft, playerdown;
    int Screenw = 800;
    int Screenh = 600;

    innit() : window(nullptr) {
        window = new sf::RenderWindow(sf::VideoMode(Screenw, Screenh), "window", sf::Style::Default);
        window->setFramerateLimit(60);
        window->clear();
        window->display();

        playerTex.loadFromFile("assets/player.png");
        boardTex.loadFromFile("assets/path.png");
        playerRightTex.loadFromFile("assets/rightsprite.png");
        playerleftTex.loadFromFile("assets/leftsprite.png");
        playerdownTex.loadFromFile("assets/downsprite.png");
        playerupTex.loadFromFile("assets/upsprite.png");

        board.setTexture(boardTex);
        player.setTexture(playerTex);
        playerRight.setTexture(playerRightTex);
        playerup.setTexture(playerupTex);
        playerleft.setTexture(playerleftTex);
        playerdown.setTexture(playerdownTex);

        text.setFont(font);

        if (!font.loadFromFile("fonts/serif_pixel-7.ttf")) throw "Font not loaded";
    }

    bool running() {
        return this->window->isOpen();
    }

    void pollevents() {
        while (window->pollEvent(e)) {
            if (e.type == sf::Event::Closed) {
                window->close();
            }
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Escape) {
                    window->close();
                }
            }
        }
    }

    ~innit() {
        if (window) {
            window->close();
            delete window;
        }
    }
};

class game1{

};


class game {
    innit core;



    int frameWidth = 86;
    int frameHeight = 122;
    int currentFrame = 0;
    int numFrames = 3;

    float speed = 100.f;
    sf::Clock clock;
    float animationSpeed = 0.1f;
    float elapsedTime = 0.f;

    char moving = ' ';

public:
    game() {
        core.player.setPosition(280.f, 510.f);
        core.player.setScale(0.4f, 0.4f);

        core.playerRight.setPosition(280.f, 510.f);
        core.playerRight.setScale(0.4f, 0.4f);
        core.playerRight.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));

        core.playerup.setPosition(280.f, 510.f);
        core.playerup.setScale(0.4f, 0.4f);
        core.playerup.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));

        core.playerleft.setPosition(280.f, 510.f);
        core.playerleft.setScale(0.4f, 0.4f);
        core.playerleft.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));

        core.playerdown.setPosition(280.f, 510.f);
        core.playerdown.setScale(0.4f, 0.4f);
        core.playerdown.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    }

    void playermovinganimation(float deltaTime){
        elapsedTime += deltaTime;
            if (elapsedTime >= animationSpeed) {
                currentFrame = (currentFrame + 1) % numFrames;
    
                switch (moving) {
                    case 'w':
                        core.playerup.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                        break;
                    case 'a':
                        core.playerleft.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                        break;
                    case 's':
                        core.playerdown.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                        break;
                    case 'd':
                        core.playerRight.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                        break;
                }
                elapsedTime = 0.f;
            }
    }

    void gameselction(sf::Vector2f pos){
        pos.y += (118 * 0.4);
        pos.x += 19 + 0.4;
        if(pos.x>239 && pos.x<272){
            if(pos.y<335 && pos.y>320){
                std::cout<<"game1"<<std::endl;
                core.text.setString("Hello World");
                core.text.setCharacterSize(24);  // size in pixels  
                core.text.setFillColor(sf::Color::White);
                core.text.setPosition(50.f, 50.f);
                core.window->clear();
                core.window->draw(core.text);
                core.window->display();
                //game 1 will be called over here

                core.player.setPosition(243.f-(19*0.4),336.f-(118.f*0.4));
                core.playerup.setPosition(243.f-(19*0.4),336.f-(118.f*0.4));
                core.playerleft.setPosition(243.f-(19*0.4),336.f-118.f*0.4);
                core.playerdown.setPosition(243.f-(19*0.4),336.f-118.f*0.4);
                core.playerRight.setPosition(243.f-(19*0.4),336.f-118.f*0.4);
            }
        }
        if(pos.x>665 && pos.x<694){
            if(pos.y<269 && pos.y>220){
                std::cout<<"game2"<<std::endl;
                core.text.setString("Hello World");
                core.text.setCharacterSize(24);  // size in pixels  
                core.text.setFillColor(sf::Color::White);
                core.text.setPosition(50.f, 50.f);
                core.window->clear();
                core.window->draw(core.text);
                core.window->display();
                //game 2 will be called over here

                core.player.setPosition(668.f-(19*0.4),269.f-(118.f*0.4));
                core.playerup.setPosition(668.f-(19*0.4),269.f-(118.f*0.4));
                core.playerleft.setPosition(668.f-(19*0.4),269.f-118.f*0.4);
                core.playerdown.setPosition(668.f-(19*0.4),269.f-118.f*0.4);
                core.playerRight.setPosition(668.f-(19*0.4),269.f-118.f*0.4);
            }
        }
        if(pos.x>752 && pos.x<788){
            if(pos.y<488 && pos.y>470){
                std::cout<<"game3"<<std::endl;
                core.text.setString("Hello World");
                core.text.setCharacterSize(24);  // size in pixels  
                core.text.setFillColor(sf::Color::White);
                core.text.setPosition(50.f, 50.f);
                core.window->clear();
                core.window->draw(core.text);
                core.window->display();
                //game 3 will be called over here

                core.player.setPosition(755.f-(19*0.4),489.f-(118.f*0.4));
                core.playerup.setPosition(755.f-(19*0.4),489.f-(118.f*0.4));
                core.playerleft.setPosition(755.f-(19*0.4),489.f-(118.f*0.4));
                core.playerdown.setPosition(755.f-(19*0.4),489.f-(118.f*0.4));
                core.playerRight.setPosition(755.f-(19*0.4),489.f-(118.f*0.4));
                
            }
        }

    }

    bool iscollide(sf::Vector2f pos) {
        bool collide = false;

        pos.y += (118 * 0.4);
        pos.x += 19 + 0.4;

        if (pos.y > 569 || pos.x > 797)
            collide = true;

       if(pos.x>216 && pos.x<387){
            if((pos.y<516 && pos.y>500) || (pos.y>399 && pos.y<450)){
                collide =true;
            }
        }
        if(pos.y>399 && pos.y<516){
            if((pos.x>216 && pos.x<230) || (pos.x<387 && pos.x>376)){
                collide=true;
            }
        }
        if ((pos.x > 484 && pos.x < 730) || (pos.x > 756 && pos.x < 798)) {
            if (pos.y < 535 && pos.y > 512) {
                collide = true;
            }
        }
        if (pos.x > 694 && pos.x < 797) {
            if (pos.y < 487 && pos.y > 470) {
                collide = true;
            }
        }
        if (pos.y > 487 && pos.y < 535) {
            if (pos.x < 694 && pos.x > 681) {
                collide = true;
            }
        }
        if (pos.x > 57 && pos.x < 191) {
            if (pos.y > 550 && pos.y < 570) {
                collide = true;
            }
        }
        if (pos.y > 496 && pos.y < 551) {
            if (pos.x < 57) {
                collide = true;
            }
        }
        if (pos.x > 56 && pos.x < 120) {
            if (pos.y < 496) {
                collide = true;
            }
        }
        if ((pos.x > 120 && pos.x < 665) || (pos.x > 694)) {
            if (pos.y < 296) {
                collide = true;
            }
        }
        if (pos.x > 665 && pos.x < 694) {
            if (pos.y < 268) {
                collide = true;
            }
        }
        if (pos.x > 167 && pos.x < 437) {
            if (pos.y < 334) {
                collide = true;
            }
        }
        if (pos.y < 535 && pos.y > 352) {
            if (pos.x > 484 && pos.x < 496) {
                collide = true;
            }
        }
        if (pos.x > 484) {
            if ((pos.y > 349 && pos.y < 352)) {
                collide = true;
            }
        }

        return collide;
    }


    void update() {
        float dx = 0.f, dy = 0.f;
        float deltaTime = clock.restart().asSeconds();

        // poll events
        core.pollevents();

        // key press detection
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) moving = 'w';
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) moving = 'a';
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) moving = 's';
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) moving = 'd';
        else moving = ' ';

        if (moving != ' ') {
            switch (moving) {
                case 'w': dy = -speed * deltaTime; break;
                case 'a': dx = -speed * deltaTime; break;
                case 's': dy =  speed * deltaTime; break;
                case 'd': dx =  speed * deltaTime; break;
            }

            sf::Vector2f pos = core.player.getPosition() + sf::Vector2f(dx, dy);

            if (!iscollide(pos)) {
                  switch (moving)
                {
                case 'w':
                    core.playerup.move(0.f,-speed*deltaTime);
                    core.playerdown.move(0.f,-speed*deltaTime);
                    core.playerleft.move(0.f,-speed*deltaTime);
                    core.playerRight.move(0.f,-speed*deltaTime);
                    core.player.move(0.f,-speed*deltaTime);
                    break;
                case 'a':
                    core.playerup.move(-speed*deltaTime,0.f);
                    core.playerdown.move(-speed*deltaTime,0.f);
                    core.playerleft.move(-speed*deltaTime,0.f);
                    core.playerRight.move(-speed*deltaTime,0.f);
                    core.player.move(-speed*deltaTime,0.f);
                    break;
                case 's':
                    core.playerup.move(0.f,speed*deltaTime);
                    core.playerdown.move(0.f,speed*deltaTime);
                    core.playerleft.move(0.f,speed*deltaTime);
                    core.playerRight.move(0.f,speed*deltaTime);
                    core.player.move(0.f,speed*deltaTime);
                    break;
                case 'd':   
                    core.playerup.move(speed*deltaTime,0.f);
                    core.playerdown.move(speed*deltaTime,0.f);
                    core.playerleft.move(speed*deltaTime,0.f);
                    core.playerRight.move(speed * deltaTime, 0.f);
                    core.player.move(speed * deltaTime, 0.f);
                    break;
                default:
                    break;
                }

            }
            playermovinganimation(deltaTime);
            gameselction(pos);
        }
    }

    // animation

    void render() {
        core.window->clear();

        core.window->draw(core.board);

        if (moving != ' ') {
            switch (moving) {
                case 'w': core.window->draw(core.playerup); break;
                case 'a': core.window->draw(core.playerleft); break;
                case 's': core.window->draw(core.playerdown); break;
                case 'd': core.window->draw(core.playerRight); break;
            }
        } 
        else {
            core.window->draw(core.player);
        }

        core.window->display();
    }

    void run() {
        while (core.running()) {
            update();
            render();
        }
    }
};


int main() {
    game g;
    g.run();
    return 0;
}
