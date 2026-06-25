#include <SFML/Graphics.hpp>
#include <iostream>

void gameselction(){
    // if()
}

int main() {
    int frameWidth = 86;
    int frameHeight = 122;
    int currentFrame = 0;
    int numFrames = 3;

    float speed = 100.f;

    sf::RenderWindow window(sf::VideoMode(800, 600), "Smooth Animation");

    sf::Texture playerTex, boardTex, playerRightTex, playerleftTex, playerdownTex, playerupTex;
    playerTex.loadFromFile("assets/player.png");
    boardTex.loadFromFile("assets/path.png");
    playerRightTex.loadFromFile("assets/rightsprite.png");
    playerleftTex.loadFromFile("assets/leftsprite.png");
    playerdownTex.loadFromFile("assets/downsprite.png");
    playerupTex.loadFromFile("assets/upsprite.png");


    sf::Sprite board(boardTex);
    sf::Sprite player(playerTex);
    sf::Sprite playerRight(playerRightTex);
    sf::Sprite playerup(playerupTex);
    sf::Sprite playerleft(playerleftTex);
    sf::Sprite playerdown(playerdownTex); 
    

    player.setPosition(280.f, 510.f);
    player.setScale(0.4f, 0.4f);

    playerRight.setPosition(280.f, 510.f);
    playerRight.setScale(0.4f, 0.4f);
    playerRight.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    
    playerup.setPosition(280.f, 510.f);
    playerup.setScale(0.4f, 0.4f);
    playerup.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    
    playerleft.setPosition(280.f, 510.f);
    playerleft.setScale(0.4f, 0.4f);
    playerleft.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    
    playerdown.setPosition(280.f, 510.f);
    playerdown.setScale(0.4f, 0.4f);
    playerdown.setTextureRect(sf::IntRect(0, 0, frameWidth, frameHeight));
    
    sf::Clock clock;
    float animationSpeed = 0.1f;
    float elapsedTime = 0.f;
    char moving= ' ';
    
    while (window.isOpen()) {
        sf::Event e;
        float dx = 0.f, dy = 0.f;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                window.close();

            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::W)
                    moving = 'w';
                if (e.key.code == sf::Keyboard::A)
                    moving = 'a';
                if (e.key.code == sf::Keyboard::S)
                    moving = 's';
                if (e.key.code == sf::Keyboard::D)
                    moving = 'd';
            }
            
            if (e.type == sf::Event::KeyReleased) {
                moving = ' ';
            }
            if(e.type ==  sf::Event::MouseButtonPressed){
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                std::cout << "Mouse: " << mousePos.x << ", " << mousePos.y << std::endl;
            }
            
        }

        // Update animation
        float deltaTime = clock.restart().asSeconds();
        if (moving!=' ') {
            switch (moving) {
                case 'w': dy = -speed * deltaTime; break;
                case 'a': dx = -speed * deltaTime; break;
                case 's': dy =  speed * deltaTime; break;
                case 'd': dx =  speed * deltaTime; break;
            }
            sf::Vector2f pos = player.getPosition() + sf::Vector2f(dx, dy);
            pos.y += (118*0.4);
            pos.x += 19+0.4;
            bool collide = false;
            if(pos.y>569 || pos.x>797){
                collide = true;
            }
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
            if((pos.x>484 && pos.x<730) || (pos.x>756 && pos.x<798)){
                if(pos.y<535 && pos.y>512){
                    collide = true;
                }
            }
            if(pos.x>694 && pos.x<797){
                if(pos.y<487 && pos.y>486){
                    collide = true;
                }
            }
            if(pos.y>487 && pos.y<535){
                if(pos.x<694 && pos.x>681){
                    collide = true;
                }
            }
            if(pos.x>57 && pos.x<191){
                if(pos.y>550 && pos.y<570){
                    collide = true;
                }
            }
            if(pos.y>496 && pos.y <551){
                if(pos.x<57){
                    collide = true;
                }
            }
            if(pos.x>56 && pos.x<120){
                if(pos.y<496){
                    collide = true;
                }
            }
            if((pos.x>120 && pos.x<665) || (pos.x>694)){
                if(pos.y<296){
                    collide = true;
                }
            }
            if(pos.x>665 && pos.x<694){
                if(pos.y<268){
                    collide = true;
                }
            }
            if(pos.x>167 && pos.x<437){
                if(pos.y<334){
                    collide = true;
                }
            }
            if(pos.y<535 && pos.y>352){
                if(pos.x>484 && pos.x<496){
                    collide = true;
                }
            }
            if(pos.x>484){
                if((pos.y>349 && pos.y<352)){
                    collide = true;
                }
            }

            if(collide == false){
                switch (moving)
                {
                case 'w':
                    playerup.move(0.f,-speed*deltaTime);
                    playerdown.move(0.f,-speed*deltaTime);
                    playerleft.move(0.f,-speed*deltaTime);
                    playerRight.move(0.f,-speed*deltaTime);
                    player.move(0.f,-speed*deltaTime);
                    break;
                case 'a':
                    playerup.move(-speed*deltaTime,0.f);
                    playerdown.move(-speed*deltaTime,0.f);
                    playerleft.move(-speed*deltaTime,0.f);
                    playerRight.move(-speed*deltaTime,0.f);
                    player.move(-speed*deltaTime,0.f);
                    break;
                case 's':
                    playerup.move(0.f,speed*deltaTime);
                    playerdown.move(0.f,speed*deltaTime);
                    playerleft.move(0.f,speed*deltaTime);
                    playerRight.move(0.f,speed*deltaTime);
                    player.move(0.f,speed*deltaTime);
                    break;
                case 'd':   
                    playerup.move(speed*deltaTime,0.f);
                    playerdown.move(speed*deltaTime,0.f);
                    playerleft.move(speed*deltaTime,0.f);
                    playerRight.move(speed * deltaTime, 0.f);
                    player.move(speed * deltaTime, 0.f);
                    break;
                default:
                    break;
                }

                
            }
        } else {
            currentFrame = 0;
            
        }

        elapsedTime += deltaTime;
        if (elapsedTime >= animationSpeed) {
            currentFrame = (currentFrame + 1) % numFrames;
            switch(moving){
                case 'w':
                    playerup.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                    break;
                case 'a':
                    playerleft.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                    break;
                case 's':
                    playerdown.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                    break;
                case 'd':
                    playerRight.setTextureRect(sf::IntRect(currentFrame * frameWidth, 0, frameWidth, frameHeight));
                    break;
            }
            elapsedTime = 0.f;
        }

        // Draw everything
        window.clear();
        window.draw(board);
        if (moving!=' '){
            switch(moving){
                case 'w':
                    window.draw(playerup);
                    break;
                case 'a':
                    window.draw(playerleft);
                    break;
                case 's':
                    window.draw(playerdown);
                    break;
                case 'd':
                    window.draw(playerRight);
                    break;
            }
        }
        else{
            window.draw(player);
        }
        window.display();
    }
}
