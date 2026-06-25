#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include<ctime>
#include<cstdlib>
#include<cmath>
#include<iostream>

class innit{
    protected:
        sf::RenderWindow* window;
        sf::Font font;
        sf::Event e;
        sf::Texture playertex, boardtex;
        int Screenw = 800; 
        int Screenh = 600; 
    public:
        innit():window(nullptr){
            window = new sf::RenderWindow(sf::VideoMode(Screenw,Screenh),"window",sf::Style::Default);
            window->setFramerateLimit(60);
            window->clear();
            window->display();
            if (!playertex.loadFromFile("assets/player.png")) throw "playerTex failed";
            if (!boardtex.loadFromFile("assets/path.png")) throw "boardTex failed";

            if (!font.loadFromFile("fonts/serif_pixel-7.ttf")) throw "Font not loaded";
        }
        
        bool running(){
            return this->window->isOpen();
        }

        void clean(){
            
        }
        void pollevents(){
            while(window->pollEvent(e)){
                if(e.type == sf::Event::Closed){
                    window->close();
                }
                if(e.type == sf::Event::KeyPressed){
                    if(e.key.code == sf::Keyboard::Escape){
                        window->close();
                    }
                }
            }
        }
        ~innit() {
            if(window) {
            window->close();
            delete window;
            }
        }
};


class inputs{

};


int main(){
    innit game;
    while(game.running()){
        game.pollevents();
    }
}