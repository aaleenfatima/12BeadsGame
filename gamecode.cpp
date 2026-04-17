#include <SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include<fstream>
using namespace std;
using namespace sf;
bool checkWinner(const Sprite s[][6], int irow, int icow) {
    // Get the texture of the current player
    const sf::Texture* currentTexture = s[irow][icow].getTexture();

    // Check horizontally
    int count = 0;
    for (int i = 0; i < 6; ++i) {
        if (s[irow][i].getTexture() == currentTexture) {
            count++;

            if (count == 4) return true;  // Player wins
        }
        else {
            count = 0;
        }
    }

    // Check vertically
    count = 0;
    for (int i = 0; i < 6; ++i) {
        if (s[i][icow].getTexture() == currentTexture) {
            count++;
            if (count == 4) return true;  // Player wins
        }
        else {
            count = 0;
        }
    }

    // Check diagonally (from top-left to bottom-right)
    count = 0;
    for (int i = -3; i <= 3; ++i) {
        int row = irow + i;
        int col = icow + i;
        if (row >= 0 && row < 6 && col >= 0 && col < 6 &&
            s[row][col].getTexture() == currentTexture) {
            count++;
            if (count == 4) return true;  // Player wins
        }
        else {
            count = 0;
        }
    }

    // Check diagonally (from top-right to bottom-left)
    count = 0;
    for (int i = -3; i <= 3; ++i) {
        int row = irow - i;
        int col = icow + i;
        if (row >= 0 && row < 6 && col >= 0 && col < 6 &&
            s[row][col].getTexture() == currentTexture) {
            count++;
            if (count == 4) return true;  // Player wins
        }
        else {
            count = 0;
        }
    }

    return false;  // No winner yet
}

bool SpritePressed(const sf::Sprite& sprite, const sf::RenderWindow& window) {

    FloatRect spriteBounds = sprite.getGlobalBounds();
    Vector2i mousePosition = Mouse::getPosition(window);
    return spriteBounds.contains(static_cast<float>(mousePosition.x), static_cast<float>(mousePosition.y));
}

void swapPositions(Sprite& sprite1, Sprite& sprite2) {
    float tempX = sprite1.getPosition().x;
    float tempY = sprite1.getPosition().y;
    sprite1.setPosition(sprite2.getPosition().x, sprite2.getPosition().y);
    sprite2.setPosition(tempX, tempY);
}

bool canSwap(const Texture& tex, const sf::Sprite& sourceSprite, const sf::Sprite& destinationSprite) {
    // Extract images from sprites
    Image sourceImage = sourceSprite.getTexture()->copyToImage();
    Image destinationImage = destinationSprite.getTexture()->copyToImage();
    Image targetImage = tex.copyToImage();

    // Check if the destination sprite has the exact target texture
    if (destinationImage.getSize() != targetImage.getSize()) {
        std::cout << "Cannot swap. Destination sprite does not have the target texture." << std::endl;
        return false;
    }

    // Compare pixel values
    for (unsigned int x = 0; x < targetImage.getSize().x; ++x) {
        for (unsigned int y = 0; y < targetImage.getSize().y; ++y) {
            sf::Color destinationColor = destinationImage.getPixel(x, y);
            sf::Color targetColor = targetImage.getPixel(x, y);

            // If pixel values differ, textures don't match
            if (destinationColor != targetColor) {
                std::cout << "Cannot swap. Destination sprite does not have the target texture." << std::endl;
                std::cout << "Pixel mismatch at (" << x << ", " << y << ")" << std::endl;
                return false;
            }
        }
    }


    return true;
}
string assignemntToss() {
    srand(static_cast<unsigned int>(std::time(0)));
    int result = rand() % 2;

    return (result == 0) ? "Heads" : "Tails";
}
string selectiontoss() {
    std::srand(static_cast<unsigned int>(std::time(0)));

    int result = rand() % 2;
    return (result == 0) ? "Heads" : "Tails";
}

// ...
int main() {
    int irow = 0, icow = 0, turn = 0;

    RenderWindow window1(sf::VideoMode(1800, 1000), "Window 1");
    SoundBuffer soundBuffer;
    soundBuffer.loadFromFile("sunflowe.mp3");
    if (!soundBuffer.loadFromFile("sunflowe.mp3")) {
        // Handle error: unable to load the audio file
        return -1;
    }
    Sound sound;
    sound.setBuffer(soundBuffer);
    sound.play();
    sound.setVolume(100);
    Texture start;
    if (!start.loadFromFile("start.png")) {
        // Handle loading failure
        return 1;
    }

    Sprite background(start);


    Clock timer;
    float visibilityDuration = 8.0f;
    float visibilityduration1 = 4.0f;
    Font montessarat;
    if (!montessarat.loadFromFile("fontgame.ttf")) {
        // Handle font loading error
        return EXIT_FAILURE;
    }

    Text player1, player2, firsturn;

    string player1Result = assignemntToss();
    string player2Result = (player1Result == "Heads") ? "Tails" : "Heads";
    string tossResult = selectiontoss();

    player1.setFont(montessarat);
    player1.setCharacterSize(60);
    player1.setFillColor(sf::Color::White);
    player1.setStyle(sf::Text::Bold);
    player1.setPosition(100.0f, 200.0f);

    player2.setFont(montessarat);
    player2.setCharacterSize(60);
    player2.setFillColor(sf::Color::White);
    player2.setStyle(sf::Text::Bold);
    player2.setPosition(100.0f, 300.0f);

    firsturn.setFont(montessarat);
    firsturn.setCharacterSize(60);
    firsturn.setFillColor(sf::Color::Red);
    firsturn.setStyle(sf::Text::Bold);
    firsturn.setPosition(50.0f, 400.0f);

    if (player1Result == "Heads" && tossResult == "Heads") {
        player1.setString("PLAYER 1 = HEADS");
        player2.setString("PLAYER 2 = TAILS");
        firsturn.setString("WINNER OF TOSS IS PLAYER 1 \n PLAYER 1 = RED  \n PLAYER 2 =GREEN");
    }
    else if (player1Result == "Tails" && tossResult == "Tails") {
        player1.setString("PLAYER 1 = TAILS");
        player2.setString("PLAYER 2 = HEADS");
        firsturn.setString("WNNER OF TOSS IS PLAYER 1 \n PLAYER 1 = RED  \n PLAYER 2 =GREEN");
    }
    else  if (player2Result == "Heads" && tossResult == "Heads") {
        player2.setString("PLAYER 2 = HEADS");
        player1.setString("PLAYER 1 = TAILS");
        firsturn.setString("WINNER OF TOSS IS PLAYER 2 \n PLAYER 2 = RED  \n PLAYER 1 =GREEN");
    }
    else if (player2Result == "Tails" && tossResult == "Tails") {
        player2.setString("PLAYER 2 = TAILS");
        player1.setString("PLAYER 1 = HEADS");
        firsturn.setString("WINNER OF TOSS IS PLAYER 2 \n PLAYER 2 = RED  \n PLAYER 1 =GREEN");
    }
    while (window1.isOpen()) {
        sf::Event event;
        while (window1.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window1.close();
            }
        }
        if (timer.getElapsedTime().asSeconds() > visibilityduration1) {
            background.setPosition(Vector2f(-1000.0f, -1000.0f));
        }

        if (timer.getElapsedTime().asSeconds() > visibilityDuration) {
            // Make the object invisible or remove it
            player1.setPosition(Vector2f(-1000.0f, -1000.0f));
            player2.setPosition(Vector2f(-1000.0f, -1000.0f));
            firsturn.setPosition(Vector2f(-1000.0f, -1000.0f));
            // Alternatively, you can use object.setPosition(sf::Vector2f(-1000.0f, -1000.0f));
        }


        window1.clear();
        window1.draw(background);
        if (timer.getElapsedTime().asSeconds() > visibilityduration1) {
            window1.draw(player1);
            window1.draw(player2);
            window1.draw(firsturn);
        }


        window1.display();


    }
    RenderWindow window2(VideoMode(1800, 1000), "12 BEAD GAME");

    Texture texture;
    texture.loadFromFile("gameboardfinal.png");
    Sprite sprite(texture);


    Texture hsTexture;
    hsTexture.loadFromFile("circle.png");
    Sprite hsqaure(hsTexture);
    hsqaure.setPosition(2000, 2000);

    const int i = 6;
    const int j = 6;

    Texture t[i][j];
    Sprite s[i][j];

    Texture tex[3];

    tex[0].loadFromFile("greenfinal.png");
    tex[1].loadFromFile("redfinal.png");
    tex[2].loadFromFile("clear.png");
    
    for (int p = 0; p < 5; p++) {
        for (int q = 0; q < 2; q++) {
            t[p][q] = tex[0];
        }
    }
    t[1][2] = tex[0];
    t[0][2] = tex[0];
    t[2][2] = tex[2];
    t[3][2] = tex[1];
    t[4][2] = tex[1];
    for (int p = 0; p < 5; p++) {
        for (int q = 3; q < 5; q++) {
            t[p][q] = tex[1];
        }
    }

    for (int z = 0; z < i; ++z) {
        for (int y = 0; y < j; ++y) {
            s[z][y].setTexture(t[z][y]);
            s[z][y].setPosition(z * 420, y * 220);
        }
    }

    int z = 0;
    int y = 0;
    int m = 0;
    int n = 0;
    int yy = 0;
    int zz = 0;
    ofstream out;
    out.open("game.txt");
    ifstream in;
    in.open("game.txt");
    //first red
    while (window2.isOpen()) {

        Event event;
        while (y == 0) {
            irow = m;
            icow = n;
            while (window2.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window2.close();
                }
                else if (event.type == Event::KeyPressed) {
                    if (event.key.code == Keyboard::R) {
                        int arr[5][5] = { 0 };

                        //output resume updating game
                        for (int i = 0; i < 5; i++) {
                            for (int j = 0; j < 5; j++) {
                                arr[i][j] = i + j;
                            }
                        }
                        for (int i = 0; i < 5; i++) {
                            for (int j = 0; j < 5; j++) {
                                out << arr[i][j] << "\t";
                            }out << endl;
                        }
                        cout << "resume game";
                    }
                    // Restart game when S key is pressed
                    else if (event.key.code == Keyboard::S) {

                        cout << "new game";
                        // Save the initial state
                        int arr2[5][5];

                        //input 
                        for (int i = 0; i < 5; i++) {
                            for (int j = 0; j < 5; j++) {
                                in >> arr2[i][j];
                            }
                        }
                        for (int i = 0; i < 5; i++) {
                            for (int j = 0; j < 5; j++) {
                                cout << arr2[i][j] << "\t";
                            }cout << endl;
                        }
                    }
                    if (event.key.code == Keyboard::Right && irow + 1 < i) {
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow + 1][icow]);
                        bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow + 2][icow]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow + 1][icow]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        if (!invalidmove) {
                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow + 1][icow]);
                                swap(s[irow][icow], s[irow + 1][icow]);
                                irow = irow + 1;
                                hsqaure.setPosition(2000, 2000);
                                cout << "u";
                                turn++;
                                break;
                            }
                            if (canMove2 && validcolor) {
                                swapPositions(s[irow][icow], s[irow + 2][icow]);
                                swap(s[irow][icow], s[irow + 2][icow]);
                                s[irow + 1][icow].setTexture(tex[2]);
                                turn++;
                                irow = irow + 2;
                                hsqaure.setPosition(2000, 2000);
                            }
                        }
                    }
                    else if (event.key.code == Keyboard::Left && irow + 1 >= 0) {
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow - 1][icow]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow - 1][icow]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        if (!invalidmove) {
                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow - 1][icow]);
                                swap(s[irow][icow], s[irow - 1][icow]);
                                irow = irow - 1;
                                hsqaure.setPosition(2000, 2000);
                                turn++;
                                break;
                            }
                            bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow - 2][icow]);

                            if (canMove2 && validcolor) {

                                swapPositions(s[irow][icow], s[irow - 2][icow]);
                                swap(s[irow][icow], s[irow - 2][icow]);
                                s[irow - 1][icow].setTexture(tex[2]);
                                irow = irow - 2;
                                hsqaure.setPosition(2000, 2000);
                                turn++;
                            }
                        }
                    }

                    else if (event.key.code == Keyboard::Down && icow + 1 < i) {
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow][icow + 1]);
                        bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow][icow + 2]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow + 1]);
                        if (!invalidmove) {


                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow][icow + 1]);
                                swap(s[irow][icow], s[irow][icow + 1]);
                                icow += 1;
                                hsqaure.setPosition(2000, 2000);
                                turn++;
                                break;
                            }
                            if (canMove2 && validcolor) {
                                swapPositions(s[irow][icow], s[irow][icow + 2]);
                                swap(s[irow][icow], s[irow][icow + 2]);
                                s[irow][icow + 1].setTexture(tex[2]);
                                turn++;
                                icow += 2;
                                hsqaure.setPosition(2000, 2000);
                            }
                        }
                    }
                    else if (event.key.code == Keyboard::Up && icow - 1 >= 0) {
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow][icow - 1]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow - 1]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        if (!invalidmove) {
                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow][icow - 1]);
                                swap(s[irow][icow], s[irow][icow - 1]);
                                icow = icow - 1;
                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                            bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow][icow - 2]);
                            if (canMove2 && validcolor) {
                                swapPositions(s[irow][icow], s[irow][icow - 2]);
                                swap(s[irow][icow], s[irow][icow - 2]);
                                s[irow][icow - 1].setTexture(tex[2]);
                                turn++;
                                icow = icow - 2;
                                hsqaure.setPosition(2000, 2000);
                            }
                        }
                    }
                    //bottom left A
                    else if (event.key.code == Keyboard::A && irow - 1 < i && icow + 1 >= 0) {
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow - 1][icow + 1]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow - 1][icow + 1]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        if (!invalidmove) {
                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow - 1][icow + 1]);
                                swap(s[irow][icow], s[irow - 1][icow + 1]);
                                icow = icow + 1;
                                irow = irow - 1;
                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                            bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow - 2][icow + 2]);
                            if (canMove2) {
                                swapPositions(s[irow][icow], s[irow - 2][icow + 2]);
                                swap(s[irow][icow], s[irow - 2][icow + 2]);
                                s[irow - 1][icow + 1].setTexture(tex[2]);
                                icow = icow + 2;
                                irow = irow - 2;
                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                        }
                    }

                    //bottom right D
                    else if (event.key.code == Keyboard::D && irow + 1 < i && icow + 1 < j) {
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow + 1][icow + 1]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow + 1][icow + 1]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        if (!invalidmove) {
                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow + 1][icow + 1]);
                                swap(s[irow][icow], s[irow + 1][icow + 1]);
                                icow = icow + 1;
                                irow = irow + 1;
                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                            bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow + 2][icow + 2]);
                            if (canMove2) {
                                swapPositions(s[irow][icow], s[irow + 2][icow + 2]);
                                swap(s[irow][icow], s[irow + 2][icow + 2]);
                                s[irow + 1][icow + 1].setTexture(tex[2]);
                                icow = icow + 2;
                                irow = irow + 2;
                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                        }
                    }

                    //top right E
                    else if (event.key.code == Keyboard::E && irow + 1 >= 0 && icow + 1 < j) {
                        cout << "u";
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow + 1][icow - 1]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow + 1][icow - 1]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        if (!invalidmove) {
                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow + 1][icow - 1]);
                                swap(s[irow][icow], s[irow + 1][icow - 1]);
                                icow = icow - 1;
                                irow = irow + 1;
                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                            bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow + 2][icow - 2]);
                            if (canMove2) {
                                swapPositions(s[irow][icow], s[irow + 2][icow - 2]);
                                swap(s[irow][icow], s[irow + 2][icow - 2]);
                                s[irow + 1][icow - 1].setTexture(tex[2]);
                                icow = icow - 2;
                                irow = irow + 2;

                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                        }
                    }
                    //top left Q
                    else if (event.key.code == Keyboard::Q && irow - 1 >= 0 && icow - 1 >= 0) {
                        bool canMove1 = canSwap(tex[2], s[irow][icow], s[irow - 1][icow - 1]);
                        bool validcolor = canSwap(tex[turn % 2], s[irow][icow], s[irow - 1][icow - 1]);
                        bool invalidmove = canSwap(tex[turn % 2], s[irow][icow], s[irow][icow]);
                        if (!invalidmove) {
                            if (canMove1) {
                                swapPositions(s[irow][icow], s[irow - 1][icow - 1]);
                                swap(s[irow][icow], s[irow - 1][icow - 1]);
                                icow = icow - 1;
                                irow = irow - 1;
                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                            bool canMove2 = canSwap(tex[2], s[irow][icow], s[irow - 2][icow - 2]);
                            if (canMove2) {
                                swapPositions(s[irow][icow], s[irow - 2][icow - 2]);
                                swap(s[irow][icow], s[irow - 2][icow - 2]);
                                s[irow - 1][icow - 1].setTexture(tex[2]);
                                icow = icow - 2;
                                irow = irow - 2;

                                turn++;
                                hsqaure.setPosition(2000, 2000);
                                break;
                            }
                        }
                    }
                    else if (event.key.code == Keyboard::Escape) {
                        window2.close();
                    }
                    if (checkWinner(s, irow, icow)) {
                        Font montessarat;
                        if (!montessarat.loadFromFile("fontgame.ttf")) {
                            // Handle font loading error
                            return EXIT_FAILURE;
                        } Text result;
                        result.setFont(montessarat);
                        result.setCharacterSize(60);
                        result.setFillColor(sf::Color::White);
                        result.setStyle(sf::Text::Bold);
                        result.setPosition(100.0f, 200.0f);
                        if (turn % 2 == 0) {
                            result.setString("Red Won");
                            window2.draw(result);
                        }
                        else {
                            result.setString("Green Won");
                            window2.draw(result);

                        }


                    }
                }

                else if (event.type == Event::MouseButtonPressed) {
                    if (Mouse::isButtonPressed(Mouse::Left)) {
                        for (zz = 0; zz < i; zz++) {
                            for (yy = 0; yy < j; yy++) {
                                if (SpritePressed(s[zz][yy], window2)) {
                                    cout << "Pressing at index [" << zz << "][" << yy << "]" << endl;
                                    m = zz;
                                    n = yy;
                                    hsqaure.setPosition(zz * 420, yy * 220);
                                }
                            }
                        }

                    }
                }
                window2.clear();
                window2.draw(sprite);
                for (int u = 0; u < i; u++) {
                    for (int v = 0; v < j; v++) {
                        window2.draw(s[u][v]);
                    }
                }
                window2.draw(hsqaure);
                window2.display();
                out.close();
                in.close();

            }
        }
    }

}