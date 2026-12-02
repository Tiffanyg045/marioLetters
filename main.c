//compile with "gcc main.c -o marioLetters -lncurses -lm"
//run with "./marioLetters"
//***PLEASE SET TERMINAL TO A LARGER HEIGHT (25) PRIOR TO HITTING SPACE*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <stdbool.h>
#include <math.h>

//declaration of gamestates
typedef enum {
    IDLE,
    RUNNING,
    JUMPING,
    COLLISION,
    FALL,
    WIN
}GameState;

struct enemy{
    int enemyX;
    int enemyY;
    int moveCounterX;
};

struct star{
    int starX;
    int starY;
    bool collected;
};

GameState currentState = IDLE; //starting gamestate


char spriteChanger(char spriteVal, GameState currentState);//tiff add
int randomizer(char direction, int worldLength);//angie add
void gameOver(void);//angietues add
void gameWin(void);//angietues add
int collisionChecker(struct enemy enemies[], int numEnemies, int holes[]);//tiffmon add
void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX);//angiemon add
void drawStars(struct star stars[], int numStars, int cameraX);//angiemon add
void drawCastle(int screenX);//tiff add
void drawMario(bool stario, int Y, int X, char sprite);//tiffmon add
bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]);//angiemon add
void drawCastleBuffer(int y, int x, const char *line);//tiff add
void updateGame(struct enemy enemies[], int numEnemies, int holes[], struct star stars[], int numStars, char floor[]);
void marioMovement(int marioUp);


int cameraX = 0; //camera location used to scroll //tifftues 
int cameraY = 0; //may not need but the camera Y location //tiff tues
bool started = false; //tifftues add
char sprite; //angietues add
float oldMarioX = 0.0f; //tifftues add
float oldMarioY = 20.0f; //tifftues add
int collision = -1; //angietues add
int screenX; //tifftues add
bool gameWon = false; //angietues add
bool stario = false; //angietues add
float starioStartX = -1; //tifftues add

//angie3 just add "int main(){ return 0;}" so the main is in there so it doesn't look weird
int main(){
    

    //printf("Working");

    //sprite = spriteChanger('I',IDLE); //starting sprite for character
    initscr();//angie4 just this line
    //tiff5mon start
    if(LINES < 25){
        endwin();
        printf("Please resize terminal to at least 25 rows.\n");
        return 0;
    }
    keypad(stdscr, TRUE); 
    noecho();
    curs_set(0);
    //angie4mon start
    srand(time(NULL));
    worldLength = 200;//(rand() % 500) + 300;
    
    //use these to change the font colors
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK); //enemy color
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); //star color
    init_pair(3, COLOR_GREEN, COLOR_BLACK); //stario color
//angie4mon end
    if(started == false){
        mvprintw(0,10, "Press space to start");
    } else {
        clrtoeol();
        refresh();
    }    

    noecho(); //stops the key entered from being entered more than once per button press
    nodelay(stdscr, TRUE); //makes it so the frame are not waiting for another input each frame
    move(marioY,marioX);

    //angie5 start//compile with "gcc main.c -o marioLetters -lncurses -lm"
//run with "./marioLetters"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <stdbool.h>
#include <math.h>

//declaration of gamestates
typedef enum {
    IDLE, //Removal: may not need idle
    RUNNING,
    JUMPING,
    COLLISION,
    FALL,
    WIN
}GameState;

GameState currentState = IDLE; //starting gamestate

struct enemy{
    int enemyX;
    int enemyY;
    int moveCounterX;
};

struct star{
    int starX;
    int starY;
    bool collected;
};


int randomizer(char direction, int worldLength);
char spriteChanger(char spriteVal, GameState currentState);
void gameOver(void);
void gameWin(void);
void drawCastle(int screenX);
void drawCastleBuffer(int y, int x, const char *line);
bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]);
void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX);
void drawStars(struct star stars[], int numStars, int cameraX);
void drawMario(bool stario, int Y, int X, char sprite);
int collisionChecker(struct enemy enemies[], int numEnemies, int holes[]);
void updateGame(struct enemy enemies[], int numEnemies, int holes[], struct star stars[], int numStars, char floor[]);
void marioMovement(int marioUp);

char starSprite = '*'; 
char enemiesSprite = 'E'; 
int worldLength = 200; 
int floorHeight = 20;
int worldX = 0; //world X location 
int worldY = 0; //may not need but the world Y lo
float marioX = 0.0f;
float marioY = 20.0f;
int key; //use for t//he user input value
bool quit = false; //use to keep game loop running
int collisionX;
int collisionY = 10;
bool hole = false;
char sprite;
int collision = -1;
bool gameWon = false; 
bool stario = false;
int cameraX = 0; //camera location used to scroll
int cameraY = 0; //may not need but the camera Y location
bool started = false;
float oldMarioX = 0.0f;
float oldMarioY = 20.0f;
int screenX;
float starioStartX = -1;

int main (){
    
    initscr();

    //output to make sure can see the castle at the end
    if(LINES < 25){
        endwin();
        printf("Please resize terminal to at least 25 rows.\n");
        return 0;
    }
    keypad(stdscr, TRUE); 
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE); //makes it so the frame are not waiting for another input each frame
    move(marioY,marioX);
    
    if(started == false){
        mvprintw(0,10, "Press space to start");
    } else {
        clrtoeol();
        refresh();
    }   
    int numEnemies = worldLength/20;
    struct enemy enemies[numEnemies];

    srand(time(NULL));
    //set level length to 200 for presentation purposes
    worldLength = 200;//(rand() % 500) + 300;
    
    //these to change the font colors
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK); //enemy color
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); //star color
    init_pair(3, COLOR_GREEN, COLOR_BLACK); 
    
    char floor[worldLength];
    int holes[numEnemies];

     for(int f = 0; f < worldLength; f++){
        floor[f] = '_';
    }
    int h =0;
    for(int e = 0; e < numEnemies; e++){
        enemies[e].enemyX = randomizer('x', worldLength);
        enemies[e].enemyY = randomizer('y', worldLength);
        enemies[e].moveCounterX = randomizer('y', worldLength) - 18;    
        floor[enemies[e].enemyX] = ' ';
        holes[h] = enemies[e].enemyX;
    }
    int numStars = worldLength/100; 
    struct star stars[numStars];

    for(int s = 0; s < numStars; s++){
        stars[s].starX = randomizer('x', worldLength);
        stars[s].starY = randomizer('y', worldLength);
        stars[s].collected = false; 
    }

    //determine gamestates
     while(quit == false){
        
        key = getch(); // get the user's character input and assign to key
       
        refresh();

        if(marioX == worldLength+15){
            gameWon = true;
        }

        collision = collisionChecker(enemies, numEnemies, holes);

        if(!stario){
            if(starioChecker(marioX, marioY, numStars, stars)){
                    stario = true;
                    starioStartX = marioX;
            }
            collision = collisionChecker(enemies, numEnemies, holes);
        } else {
            collision = -1;

            if(marioX - starioStartX >= 25){
                stario = false;
                starioStartX = -1;
            }
        }

        if(gameWon == true){//game won
            sprite = spriteChanger('W',WIN);
            gameWin();
        
        } else { 
            if(key == 32){
                currentState = JUMPING;
                started = true; 
                sprite = spriteChanger('J',JUMPING); //jumping sprite

                while(marioY > floorHeight - 5 && !quit){//check value is under jump precipice height
                    
                    marioMovement(-1);
                    updateGame(enemies, numEnemies, holes, stars, numStars,floor);
                }

                while(marioY < floorHeight && !quit){//check character until touchdown
                    
                    marioMovement(1);    
                    updateGame(enemies, numEnemies, holes, stars, numStars, floor);     
                }

                if(marioY == floorHeight){
                    currentState = RUNNING;
                }

            } else if(currentState == RUNNING){
                sprite = spriteChanger('M',RUNNING);
                marioMovement(0);
            } else {
                sprite = spriteChanger('M',IDLE);
            }
        }
        clear();

        updateGame(enemies, numEnemies, holes, stars, numStars, floor);
        
    }
    
    endwin();
    return 0;
}



void marioMovement(int marioUp){
    int marioIncrement = 0;

    if(marioUp == 1){
        marioIncrement = 1;
    } else if (marioUp == -1){
        marioIncrement = -1;
    } else {
        marioIncrement = 0;
    }
    oldMarioX = marioX;
    oldMarioY = marioY;

    marioX++;
    marioY += marioIncrement;
}

void updateGame(struct enemy enemies[], int numEnemies, int holes[], struct star stars[], int numStars, char floor[]){
    
    if(marioX > COLS/2){
        cameraX = marioX - (COLS / 2);
    }

    collision = collisionChecker(enemies, numEnemies, holes);
    
    if(!stario){
        if(starioChecker(marioX, marioY, numStars, stars)){
                stario = true;
                starioStartX = marioX;
        }
        collision = collisionChecker(enemies, numEnemies, holes);
    } else {
        collision = -1;

        if(marioX - starioStartX >= 25){
            stario = false;
            starioStartX = -1;
        }
    }

    if(collision > -1 || marioY > floorHeight){//game over check for collision or fall
        if(collision > -1){ //collision sprite change
            sprite = spriteChanger(' ',COLLISION);
            mvaddch(enemies[collision].enemyY, enemies[collision].enemyX - cameraX,'X');
        } else { //fall sprite change
            sprite = spriteChanger('F',FALL);
        }
        drawMario(false, marioY, screenX, sprite);
        refresh();
        napms(500);
        quit = true;
        gameOver();
        return;
    }

    screenX = marioX - cameraX;

    flushinp();
    clear();

    /* draw floor */
    for(int i = 0; i < worldLength; i++){
        int groundX = i - cameraX;

        if(groundX >= 0 && groundX < COLS){
            mvaddch(floorHeight, groundX, floor[i]);
        }
    }
    screenX = marioX - cameraX;

    drawEnemies(enemies, numEnemies, cameraX);
    drawStars(stars, numStars, cameraX);
    int castleWorldX = worldLength;
    int castleScreenX = castleWorldX - cameraX;

    if(castleScreenX >= 0 && castleScreenX < COLS){
        drawCastle(castleScreenX);
    }

    if(stario == true){
        drawMario(true, marioY, screenX, sprite);
    } else{
        drawMario(false, marioY, screenX, sprite);
    }

    mvprintw(2,0,"World Length = %d", worldLength);

    mvprintw(0,0, "Press space to start");

    refresh();
    napms(50);
}

void drawMario(bool stario, int Y, int X, char sprite){

    if(stario == true){
        attron(COLOR_PAIR(3));
    }
    mvaddch(Y, X, sprite);
    attroff(COLOR_PAIR(3));
}

void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX){
    for(int e = 0; e < numEnemies; e++){
        int screenEnemyX = enemies[e].enemyX - cameraX;
        if(screenEnemyX >= 0 && screenEnemyX < COLS){
            attron(COLOR_PAIR(1));
            mvaddch(enemies[e].enemyY, screenEnemyX, enemiesSprite); //draw enemies sprites
            attroff(COLOR_PAIR(1));
        }
    }
}

void drawStars(struct star stars[], int numStars, int cameraX){

    for(int s = 0; s <numStars; s++){
        int screenStarX = stars[s].starX - cameraX;
        if(screenStarX >= 0 && screenStarX < COLS && stars[s].collected == false){
            attron(COLOR_PAIR(2));
            mvaddch(stars[s].starY, screenStarX, starSprite); 
            attroff(COLOR_PAIR(2));
        }
    }    
}

void drawCastleBuffer(int y, int x, const char *line){

    for(int i = 0; line[i] != '\0'; i++){
        int drawX = x + i;

        if(drawX < 0){
            continue;
        }

        if(drawX >= COLS){
            break;
        }
        mvaddch(y, drawX, line[i]);
    }
}

void drawCastle(int screenX){

    mvprintw(floorHeight - 14, screenX, "               |\\");
    mvprintw(floorHeight - 13, screenX,"               |/");
    mvprintw(floorHeight - 12, screenX,"               |");
    mvprintw(floorHeight - 11, screenX,"              / \\");
    mvprintw(floorHeight - 10, screenX,"             /   \\");
    mvprintw(floorHeight - 9, screenX,"            | { } |");
    mvprintw(floorHeight - 8, screenX,"           _|     |_");
    mvprintw(floorHeight - 7, screenX,"          /         \\");
    mvprintw(floorHeight - 6, screenX,"         /     /\\    \\");
    mvprintw(floorHeight - 5, screenX,"         |    |__|   |");
    mvprintw(floorHeight - 4, screenX," |   ____|           |____   |");
    mvprintw(floorHeight - 3, screenX,"/ \\ /       _______       \\ / \\");
    mvprintw(floorHeight - 2, screenX,"| |/       |  | |  |       \\| |");
    mvprintw(floorHeight - 1, screenX,"| |        |  | |  |        | |");
    mvprintw(floorHeight, screenX,"| |________|  | |  |________| |");
}

int collisionChecker(struct enemy enemies[], int numEnemies, int holes[])
{
    for(int e = 0; e < numEnemies; e++){//check all values against marios old location and new location to add consideration for the diagonal that is missed
        if((enemies[e].enemyX >= (int)fmin(oldMarioX, marioX)) && (enemies[e].enemyX <= (int)fmax(oldMarioX, marioX)) && (enemies[e].enemyY >= (int)fmin(oldMarioY, marioY)) && (enemies[e].enemyY <= (int)fmax(oldMarioY, marioY))){
            return e;
        }
    }
    for(int h = 0; h < numEnemies; h++){
        if(marioX == holes[h] && marioY == 20){
            refresh();
            quit = true;
            gameOver();
            endwin();
            return 0;
        }
    }
    return -1;
}

bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]){

    for(int i = 0; i < numStars; i++){
        if(((int)marioX == stars[i].starX) && ((int)marioY == stars[i].starY)){
            stars[i].collected = true;
            return true;
        }
    }

    return false;
}
int randomizer(char direction, int worldLength){
    
    int randVal = 0;

    if (direction == 'x'){
        randVal = (rand() % (worldLength - 20 + 1)) + 20;
    } else {
        randVal = (rand() % 3) + 18; //20-18
    }
    
    return randVal;
}
void gameOver(){
    mvprintw(floorHeight/2, (COLS-10)/2, "GAME OVER!");
    refresh();
    napms(3000); 
    endwin();
    quit = true;
}

void gameWin(){
    mvprintw(floorHeight/2, (COLS-10)/2, "GAME WIN!");
    refresh();
    napms(3000);
    endwin();
    quit = true;
}
char spriteChanger(char spriteVal, GameState currentState){
    return spriteVal;
}
    //number enemies & locations assignments
    int numEnemies = worldLength/20;
    struct enemy enemies[numEnemies];
    //angie5 end

    char floor[worldLength];
    int holes[numEnemies];

    for(int f = 0; f < worldLength; f++){
        floor[f] = '_';
    }


    int h = 0;//angieMon add this line
    //angie6 start
    for(int e = 0; e < numEnemies; e++){
        enemies[e].enemyX = randomizer('x', worldLength);
        enemies[e].enemyY = randomizer('y', worldLength);
        enemies[e].moveCounterX = randomizer('y', worldLength) - 18;
        floor[enemies[e].enemyX] = ' ';//ANGIE 
        holes[e] = enemies[e].enemyX;//ANGIE          
    }

//angieMon7 add start
    //number stars & locations assignments
    int numStars = worldLength/100; //TODO: might change this for less/more stars
    struct star stars[numStars];
//angieMon7 add end
    for(int s = 0; s < numStars; s++){
        stars[s].starX = randomizer('x', worldLength);
        stars[s].starY = randomizer('y', worldLength);
        stars[s].collected = false; 
    }//angie6 end

    //tiff add gamestate if statements for layout
    //loop while running program

    while(quit == false){
        
        
        key = getch(); // get the user's character input and assign to key
       
        refresh();
        
        //stario = starioChecker(marioX, marioY,starX, starY);
        
        //angieTues 1 start
        if(marioX == worldLength+15){
            gameWon = true;
        }

        collision = collisionChecker(enemies, numEnemies, holes);

        if(!stario){
            if(starioChecker(marioX, marioY, numStars, stars)){
                    stario = true;
                    starioStartX = marioX;
            }
            collision = collisionChecker(enemies, numEnemies, holes);
        } else {
            collision = -1;

            if(marioX - starioStartX >= 25){
                stario = false;
                starioStartX = -1;
            }
        }

        if(gameWon == true){//game won
            sprite = spriteChanger('W',WIN);
            gameWin();
        //angietues 1 end
        } else {//game playing 

            //tiffTues 1 start
            if(key == 32){//spacebar code
                currentState = JUMPING;
                started = true; //remove start prompt
                sprite = spriteChanger('J',JUMPING); //jumping sprite

                while(marioY > floorHeight - 5 && !quit){//check value is under jump precipice height
                    
                    marioMovement(-1);
                    updateGame(enemies, numEnemies, holes, stars, numStars,floor);
                }

                while(marioY < floorHeight && !quit){//check character until touchdown
                    
                    marioMovement(1);    
                    updateGame(enemies, numEnemies, holes, stars, numStars, floor);     
                }

                if(marioY == floorHeight){
                    currentState = RUNNING;
                }

            } else if(currentState == RUNNING){
                sprite = spriteChanger('M',RUNNING);
                marioMovement(0);
            } else {
                sprite = spriteChanger('M',IDLE);
            }
        }
        //tiff Tues 1 end
        //angie tues 7 start
        clear();

        updateGame(enemies, numEnemies, holes, stars, numStars, floor);
        
    }
    
    endwin();
    return 0;
}

void marioMovement(int marioUp){
    int marioIncrement = 0;

    if(marioUp == 1){
        marioIncrement = 1;
    } else if (marioUp == -1){
        marioIncrement = -1;
    } else {
        marioIncrement = 0;
    }
    oldMarioX = marioX;
    oldMarioY = marioY;

    marioX++;
    marioY += marioIncrement;
}

void updateGame(struct enemy enemies[], int numEnemies, int holes[], struct star stars[], int numStars, char floor[]){
    
    if(marioX > COLS/2){
        cameraX = marioX - (COLS / 2);
    }

    collision = collisionChecker(enemies, numEnemies, holes);
    
    if(!stario){
        if(starioChecker(marioX, marioY, numStars, stars)){
                stario = true;
                starioStartX = marioX;
        }
        collision = collisionChecker(enemies, numEnemies, holes);
    } else {
        collision = -1;

        if(marioX - starioStartX >= 25){
            stario = false;
            starioStartX = -1;
        }
    }

    if(collision > -1 || marioY > floorHeight){//game over check for collision or fall
        if(collision > -1){ //collision sprite change
            sprite = spriteChanger(' ',COLLISION);
            mvaddch(enemies[collision].enemyY, enemies[collision].enemyX - cameraX,'X');
        } else { //fall sprite change
            sprite = spriteChanger('F',FALL);
        }
        drawMario(false, marioY, screenX, sprite);
        refresh();
        napms(500);
        quit = true;
        gameOver();
        return;
    }

    screenX = marioX - cameraX;

    flushinp();
    clear();

    /* draw floor */
    for(int i = 0; i < worldLength; i++){
        int groundX = i - cameraX;

        if(groundX >= 0 && groundX < COLS){
            mvaddch(floorHeight, groundX, floor[i]);
        }
    }
    screenX = marioX - cameraX;

    drawEnemies(enemies, numEnemies, cameraX);
    drawStars(stars, numStars, cameraX);
    int castleWorldX = worldLength;
    int castleScreenX = castleWorldX - cameraX;

    if(castleScreenX >= 0 && castleScreenX < COLS){
        drawCastle(castleScreenX);
    }

    if(stario == true){
        drawMario(true, marioY, screenX, sprite);
    } else{
        drawMario(false, marioY, screenX, sprite);
    }

    mvprintw(2,0,"World Length = %d", worldLength);

    mvprintw(0,0, "Press space to start");

    refresh();
    napms(50);
}

//tiff3Mon start

void drawMario(bool stario, int Y, int X, char sprite){

    if(stario == true){
        attron(COLOR_PAIR(3));
    }
    mvaddch(Y, X, sprite);
    attroff(COLOR_PAIR(3));
    
}//tiff3Mon end
//angie1Mon start
void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX){
    for(int e = 0; e < numEnemies; e++){
        int screenEnemyX = enemies[e].enemyX - cameraX;
        if(screenEnemyX >= 0 && screenEnemyX < COLS){
            attron(COLOR_PAIR(1));
            mvaddch(enemies[e].enemyY, screenEnemyX, enemiesSprite); //draw enemies sprites
            attroff(COLOR_PAIR(1));
        }
    }
}

void drawStars(struct star stars[], int numStars, int cameraX){

    for(int s = 0; s <numStars; s++){
        int screenStarX = stars[s].starX - cameraX;
        if(screenStarX >= 0 && screenStarX < COLS && stars[s].collected == false){
            attron(COLOR_PAIR(2));
            mvaddch(stars[s].starY, screenStarX, starSprite); //draw enemies sprites
            attroff(COLOR_PAIR(2));
        }
    }
    
}//angieMon1 end
//tiffMon2 start
void drawCastleBuffer(int y, int x, const char *line){

    for(int i = 0; line[i] != '\0'; i++){
        int drawX = x + i;

        if(drawX < 0)
            continue;

        if(drawX >= COLS)
            break;

        mvaddch(y, drawX, line[i]);
    }

}//tiffMon2 start
//tiff2 start
void drawCastle(int screenX){

    drawCastleBuffer(floorHeight - 14, screenX, "               |\\");
    drawCastleBuffer(floorHeight - 13, screenX,"               |/");
    drawCastleBuffer(floorHeight - 12, screenX,"               |");
    drawCastleBuffer(floorHeight - 11, screenX,"              / \\");
    drawCastleBuffer(floorHeight - 10, screenX,"             /   \\");
    drawCastleBuffer(floorHeight - 9, screenX,"            | {P} |");
    drawCastleBuffer(floorHeight - 8, screenX,"           _|     |_");
    drawCastleBuffer(floorHeight - 7, screenX,"          /         \\");
    drawCastleBuffer(floorHeight - 6, screenX,"         /     /\\    \\");
    drawCastleBuffer(floorHeight - 5, screenX,"         |    |__|   |");
    drawCastleBuffer(floorHeight - 4, screenX," |   ____|           |____   |");
    drawCastleBuffer(floorHeight - 3, screenX,"/ \\ /       _______       \\ / \\");
    drawCastleBuffer(floorHeight - 2, screenX,"| |/       |  | |  |       \\| |");
    drawCastleBuffer(floorHeight - 1, screenX,"| |        |  | |  |        | |");
    drawCastleBuffer(floorHeight, screenX,"| |________|  | |  |________| |");
}
//tiff2 end
//tiff3 mon start
int collisionChecker(struct enemy enemies[], int numEnemies, int holes[])
{
    for(int e = 0; e < numEnemies; e++){//check all values against marios old location and new location to add consideration for the diagonal that is missed
        if((enemies[e].enemyX >= (int)fmin(oldMarioX, marioX)) && (enemies[e].enemyX <= (int)fmax(oldMarioX, marioX)) && (enemies[e].enemyY >= (int)fmin(oldMarioY, marioY)) && (enemies[e].enemyY <= (int)fmax(oldMarioY, marioY))){
            return e;
        }
    }

//TODO: something here needs a timer buffer
    for(int h = 0; h < numEnemies; h++){
        if(marioX == holes[h] && marioY == 20){
            clear();
            spriteChanger('F',FALL);
            refresh();
            quit = true;
            gameOver();
            return 0;
        }
    }

    return -1;
}//tiff3Mon end
//angie2Mon start
bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]){

    for(int i = 0; i < numStars; i++){
        if(((int)marioX == stars[i].starX) && ((int)marioY == stars[i].starY)){
            stars[i].collected = true;
            return true;
        }
    }

    return false;
}//angie2mon end
//angie7 start
int randomizer(char direction, int worldLength){
    
    int randVal = 0;

    if (direction == 'x'){
        randVal = (rand() % (worldLength - 20 + 1)) + 20;
    } else {
        randVal = (rand() % 3) + 1//compile with "gcc main.c -o marioLetters -lncurses -lm"
//run with "./marioLetters"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <stdbool.h>
#include <math.h>

//declaration of gamestates
typedef enum {
    IDLE, //Removal: may not need idle
    RUNNING,
    JUMPING,
    COLLISION,
    FALL,
    WIN
}GameState;

GameState currentState = IDLE; //starting gamestate

struct enemy{
    int enemyX;
    int enemyY;
    int moveCounterX;
};

struct star{
    int starX;
    int starY;
    bool collected;
};


int randomizer(char direction, int worldLength);
char spriteChanger(char spriteVal, GameState currentState);
void gameOver(void);
void gameWin(void);
void drawCastle(int screenX);
void drawCastleBuffer(int y, int x, const char *line);
bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]);
void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX);
void drawStars(struct star stars[], int numStars, int cameraX);
void drawMario(bool stario, int Y, int X, char sprite);
int collisionChecker(struct enemy enemies[], int numEnemies, int holes[]);
void updateGame(struct enemy enemies[], int numEnemies, int holes[], struct star stars[], int numStars, char floor[]);
void marioMovement(int marioUp);

char starSprite = '*'; 
char enemiesSprite = 'E'; 
int worldLength = 200; 
int floorHeight = 20;
int worldX = 0; //world X location 
int worldY = 0; //may not need but the world Y lo
float marioX = 0.0f;
float marioY = 20.0f;
int key; //use for t//he user input value
bool quit = false; //use to keep game loop running
int collisionX;
int collisionY = 10;
bool hole = false;
char sprite;
int collision = -1;
bool gameWon = false; 
bool stario = false;
int cameraX = 0; //camera location used to scroll
int cameraY = 0; //may not need but the camera Y location
bool started = false;
float oldMarioX = 0.0f;
float oldMarioY = 20.0f;
int screenX;
float starioStartX = -1;

int main (){
    
    initscr();

    //output to make sure can see the castle at the end
    if(LINES < 25){
        endwin();
        printf("Please resize terminal to at least 25 rows.\n");
        return 0;
    }
    keypad(stdscr, TRUE); 
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE); //makes it so the frame are not waiting for another input each frame
    move(marioY,marioX);
    
    if(started == false){
        mvprintw(0,10, "Press space to start");
    } else {
        clrtoeol();
        refresh();
    }   
    int numEnemies = worldLength/20;
    struct enemy enemies[numEnemies];

    srand(time(NULL));
    //set level length to 200 for presentation purposes
    worldLength = 200;//(rand() % 500) + 300;
    
    //these to change the font colors
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK); //enemy color
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); //star color
    init_pair(3, COLOR_GREEN, COLOR_BLACK); 
    
    char floor[worldLength];
    int holes[numEnemies];

     for(int f = 0; f < worldLength; f++){
        floor[f] = '_';
    }
    int h =0;
    for(int e = 0; e < numEnemies; e++){
        enemies[e].enemyX = randomizer('x', worldLength);
        enemies[e].enemyY = randomizer('y', worldLength);
        enemies[e].moveCounterX = randomizer('y', worldLength) - 18;    
        floor[enemies[e].enemyX] = ' ';
        holes[h] = enemies[e].enemyX;
    }
    int numStars = worldLength/100; 
    struct star stars[numStars];

    for(int s = 0; s < numStars; s++){
        stars[s].starX = randomizer('x', worldLength);
        stars[s].starY = randomizer('y', worldLength);
        stars[s].collected = false; 
    }

    //determine gamestates
     while(quit == false){
        
        key = getch(); // get the user's character input and assign to key
       
        refresh();

        if(marioX == worldLength+15){
            gameWon = true;
        }

        collision = collisionChecker(enemies, numEnemies, holes);

        if(!stario){
            if(starioChecker(marioX, marioY, numStars, stars)){
                    stario = true;
                    starioStartX = marioX;
            }
            collision = collisionChecker(enemies, numEnemies, holes);
        } else {
            collision = -1;

            if(marioX - starioStartX >= 25){
                stario = false;
                starioStartX = -1;
            }
        }

        if(gameWon == true){//game won
            sprite = spriteChanger('W',WIN);
            gameWin();
        
        } else { 
            if(key == 32){
                currentState = JUMPING;
                started = true; 
                sprite = spriteChanger('J',JUMPING); //jumping sprite

                while(marioY > floorHeight - 5 && !quit){//check value is under jump precipice height
                    
                    marioMovement(-1);
                    updateGame(enemies, numEnemies, holes, stars, numStars,floor);
                }

                while(marioY < floorHeight && !quit){//check character until touchdown
                    
                    marioMovement(1);    
                    updateGame(enemies, numEnemies, holes, stars, numStars, floor);     
                }

                if(marioY == floorHeight){
                    currentState = RUNNING;
                }

            } else if(currentState == RUNNING){
                sprite = spriteChanger('M',RUNNING);
                marioMovement(0);
            } else {
                sprite = spriteChanger('M',IDLE);
            }
        }
        clear();

        updateGame(enemies, numEnemies, holes, stars, numStars, floor);
        
    }
    
    endwin();
    return 0;
}



void marioMovement(int marioUp){
    int marioIncrement = 0;

    if(marioUp == 1){
        marioIncrement = 1;
    } else if (marioUp == -1){
        marioIncrement = -1;
    } else {
        marioIncrement = 0;
    }
    oldMarioX = marioX;
    oldMarioY = marioY;

    marioX++;
    marioY += marioIncrement;
}

void updateGame(struct enemy enemies[], int numEnemies, int holes[], struct star stars[], int numStars, char floor[]){
    
    if(marioX > COLS/2){
        cameraX = marioX - (COLS / 2);
    }

    collision = collisionChecker(enemies, numEnemies, holes);
    
    if(!stario){
        if(starioChecker(marioX, marioY, numStars, stars)){
                stario = true;
                starioStartX = marioX;
        }
        collision = collisionChecker(enemies, numEnemies, holes);
    } else {
        collision = -1;

        if(marioX - starioStartX >= 25){
            stario = false;
            starioStartX = -1;
        }
    }

    if(collision > -1 || marioY > floorHeight){//game over check for collision or fall
        if(collision > -1){ //collision sprite change
            sprite = spriteChanger(' ',COLLISION);
            mvaddch(enemies[collision].enemyY, enemies[collision].enemyX - cameraX,'X');
        } else { //fall sprite change
            sprite = spriteChanger('F',FALL);
        }
        drawMario(false, marioY, screenX, sprite);
        refresh();
        napms(500);
        quit = true;
        gameOver();
        return;
    }

    screenX = marioX - cameraX;

    flushinp();
    clear();

    /* draw floor */
    for(int i = 0; i < worldLength; i++){
        int groundX = i - cameraX;

        if(groundX >= 0 && groundX < COLS){
            mvaddch(floorHeight, groundX, floor[i]);
        }
    }
    screenX = marioX - cameraX;

    drawEnemies(enemies, numEnemies, cameraX);
    drawStars(stars, numStars, cameraX);
    int castleWorldX = worldLength;
    int castleScreenX = castleWorldX - cameraX;

    if(castleScreenX >= 0 && castleScreenX < COLS){
        drawCastle(castleScreenX);
    }

    if(stario == true){
        drawMario(true, marioY, screenX, sprite);
    } else{
        drawMario(false, marioY, screenX, sprite);
    }

    mvprintw(2,0,"World Length = %d", worldLength);

    mvprintw(0,0, "Press space to start");

    refresh();
    napms(50);
}

void drawMario(bool stario, int Y, int X, char sprite){

    if(stario == true){
        attron(COLOR_PAIR(3));
    }
    mvaddch(Y, X, sprite);
    attroff(COLOR_PAIR(3));
}

void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX){
    for(int e = 0; e < numEnemies; e++){
        int screenEnemyX = enemies[e].enemyX - cameraX;
        if(screenEnemyX >= 0 && screenEnemyX < COLS){
            attron(COLOR_PAIR(1));
            mvaddch(enemies[e].enemyY, screenEnemyX, enemiesSprite); //draw enemies sprites
            attroff(COLOR_PAIR(1));
        }
    }
}

void drawStars(struct star stars[], int numStars, int cameraX){

    for(int s = 0; s <numStars; s++){
        int screenStarX = stars[s].starX - cameraX;
        if(screenStarX >= 0 && screenStarX < COLS && stars[s].collected == false){
            attron(COLOR_PAIR(2));
            mvaddch(stars[s].starY, screenStarX, starSprite); 
            attroff(COLOR_PAIR(2));
        }
    }    
}

void drawCastleBuffer(int y, int x, const char *line){

    for(int i = 0; line[i] != '\0'; i++){
        int drawX = x + i;

        if(drawX < 0){
            continue;
        }

        if(drawX >= COLS){
            break;
        }
        mvaddch(y, drawX, line[i]);
    }
}

void drawCastle(int screenX){

    mvprintw(floorHeight - 14, screenX, "               |\\");
    mvprintw(floorHeight - 13, screenX,"               |/");
    mvprintw(floorHeight - 12, screenX,"               |");
    mvprintw(floorHeight - 11, screenX,"              / \\");
    mvprintw(floorHeight - 10, screenX,"             /   \\");
    mvprintw(floorHeight - 9, screenX,"            | { } |");
    mvprintw(floorHeight - 8, screenX,"           _|     |_");
    mvprintw(floorHeight - 7, screenX,"          /         \\");
    mvprintw(floorHeight - 6, screenX,"         /     /\\    \\");
    mvprintw(floorHeight - 5, screenX,"         |    |__|   |");
    mvprintw(floorHeight - 4, screenX," |   ____|           |____   |");
    mvprintw(floorHeight - 3, screenX,"/ \\ /       _______       \\ / \\");
    mvprintw(floorHeight - 2, screenX,"| |/       |  | |  |       \\| |");
    mvprintw(floorHeight - 1, screenX,"| |        |  | |  |        | |");
    mvprintw(floorHeight, screenX,"| |________|  | |  |________| |");
}

int collisionChecker(struct enemy enemies[], int numEnemies, int holes[])
{
    for(int e = 0; e < numEnemies; e++){//check all values against marios old location and new location to add consideration for the diagonal that is missed
        if((enemies[e].enemyX >= (int)fmin(oldMarioX, marioX)) && (enemies[e].enemyX <= (int)fmax(oldMarioX, marioX)) && (enemies[e].enemyY >= (int)fmin(oldMarioY, marioY)) && (enemies[e].enemyY <= (int)fmax(oldMarioY, marioY))){
            return e;
        }
    }
    for(int h = 0; h < numEnemies; h++){
        if(marioX == holes[h] && marioY == 20){
            refresh();
            quit = true;
            gameOver();
            endwin();
            return 0;
        }
    }
    return -1;
}

bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]){

    for(int i = 0; i < numStars; i++){
        if(((int)marioX == stars[i].starX) && ((int)marioY == stars[i].starY)){
            stars[i].collected = true;
            return true;
        }
    }

    return false;
}
int randomizer(char direction, int worldLength){
    
    int randVal = 0;

    if (direction == 'x'){
        randVal = (rand() % (worldLength - 20 + 1)) + 20;
    } else {
        randVal = (rand() % 3) + 18; //20-18
    }
    
    return randVal;
}
void gameOver(){
    mvprintw(floorHeight/2, (COLS-10)/2, "GAME OVER!");
    refresh();
    napms(3000); 
    endwin();
    quit = true;
}

void gameWin(){
    mvprintw(floorHeight/2, (COLS-10)/2, "GAME WIN!");
    refresh();
    napms(3000);
    endwin();
    quit = true;
}
char spriteChanger(char spriteVal, GameState currentState){
    return spriteVal;
}8; //20-18
    }
    
    return randVal;
}//angie7 end
//angietues 4 start
void gameOver(){
    mvprintw(floorHeight/2, (COLS-10)/2, "GAME OVER!");
    refresh();
    napms(3000); //keep this for now but may end up prompting for a new level
    endwin();
    quit = true;
}

void gameWin(){
    mvprintw(floorHeight/2, (COLS-10)/2, "GAME WIN!");
    refresh();
    napms(3000); //keep this for now but may end up prompting for a new level
    endwin();
    quit = true;
    //TODO: add game win screen
}//angietues 4end
//tiff1 start
char spriteChanger(char spriteVal, GameState currentState){
    return spriteVal;
}//tiff1 end
