//compile with "gcc main.c -o marioLetters -lncurses -lm"
//run with "./marioLetters"
//***PLEASE SET TERMINAL TO A LARGER HEIGHT (25) PRIOR TO HITTING SPACE*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <panel.h>
#include <stdbool.h> //angie1 just this line
#include <math.h>

//Removal: #define CASTLE_WIDTH 33

//declaration of gamestates
typedef enum {
    IDLE, //Removal: may not need idle
    RUNNING,
    JUMPING,
    COLLISION,
    FALL,
    WIN
}GameState;

//angie2 start
struct enemy{
    int enemyX;
    int enemyY;
    int moveCounterX;
    bool ascend; //Removal:may not need ascend
};

struct star{
    int starX;
    int starY;
    bool collected;
};
//angie2 end


GameState currentState = IDLE; //starting gamestate


char spriteChanger(char spriteVal, GameState currentState);
int randomizer(char direction, int worldLength);
void gameOver(void);
void gameWin(void);
int collisionChecker(struct enemy enemies[], int numEnemies, int holes[]);
void drawGround(void);
void drawEnemies(struct enemy enemies[], int numEnemies, int cameraX);
void drawStars(struct star stars[], int numStars, int cameraX);
void drawCastle(int screenX);
void drawMario(bool stario, int Y, int X, char sprite);
bool starioChecker(float marioX, float marioY, int numStars, struct star stars[]);
void drawCastleBuffer(int y, int x, const char *line);

float marioX = 0.0f; //the sprite's location at start
float marioY = 20.0f; //the sprite's location at start
int cameraX = 0; //camera location used to scroll
int cameraY = 0; //may not need but the camera Y location
int worldX = 0; //world X location 
int worldY = 0; //may not need but the world Y location
int floorHeight = 20;
bool started = false;
char sprite;
char starSprite = '*';
char enemiesSprite = 'E';
int worldLength;
float oldMarioX;
float oldMarioY;

//angie3 just add "int main(){ return 0;}" so the main is in there so it doesn't look weird
int main(){
    int key; //value for the user input
    int collision = -1;
    int screenX;
    bool gameWon = false;
    int collisionX; //TODO: need to initialize lower down
    int collisionY = 10;
    bool quit = false;
    bool stario = false;
    float starioStartX = -1;
    bool hole = false;

    printf("Working");

    sprite = spriteChanger('I',IDLE); //starting sprite for character
    initscr();//angie4 just this line
    if(LINES < 25){
        endwin();
        printf("Please resize terminal to at least 25 rows.\n");
        return 0;
    }
    keypad(stdscr, TRUE); 
    noecho();
    curs_set(0);
    srand(time(NULL));
    worldLength = (rand() % 500) + 300;
    
    //use these to change the font colors
    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK); //enemy color
    init_pair(2, COLOR_YELLOW, COLOR_BLACK); //star color
    init_pair(3, COLOR_GREEN, COLOR_BLACK); //stario color

    if(started == false){
        mvprintw(0,10, "Press space to start");
    } else {
        clrtoeol();
        refresh();
    }    

    noecho(); //stops the key entered from being entered more than once per button press
    nodelay(stdscr, TRUE); //makes it so the frame are not waiting for another input each frame
    move(marioY,marioX);

    //number enemies & locations assignments
    int numEnemies = worldLength/20;
    struct enemy enemies[numEnemies];

    char floor[worldLength];
    int holes[numEnemies];

    for(int f = 0; f < worldLength; f++){
        floor[f] = '_';
    }

    int h = 0;

    for(int e = 0; e < numEnemies; e++){
        enemies[e].enemyX = randomizer('x', worldLength);
        enemies[e].enemyY = randomizer('y', worldLength);
        enemies[e].moveCounterX = randomizer('y', worldLength) - 18;
        enemies[e].ascend = true;
        if(enemies[e].enemyY < floorHeight){
            floor[enemies[e].enemyX] = ' ';
            holes[h] = enemies[e].enemyX;
            h++;
        }
        
    }

    //number stars & locations assignments
    int numStars = worldLength/100; //TODO: might change this for less/more stars
    struct star stars[numStars];

    for(int s = 0; s < numStars; s++){
        stars[s].starX = randomizer('x', worldLength);
        stars[s].starY = randomizer('y', worldLength);
        stars[s].collected = false; 
    }
    

    //loop while running program
    while(quit == false){
        
        key = getch(); // get the user's character input and assign to key
       
        refresh();
        
        //stario = starioChecker(marioX, marioY,starX, starY);
        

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

        if(collision > -1 || marioY > floorHeight){//game over check for collision or fall
            if(collision > -1){ //collision sprite change
                sprite = spriteChanger(' ',COLLISION);
                mvaddch(enemies[collision].enemyY, enemies[collision].enemyX - cameraX,'X');
            } else { //fall sprite change
                sprite = spriteChanger('F',FALL);
            }
            refresh();
            quit = true;
            gameOver();
            endwin();
            return 0;

        } else if(gameWon == true){//game won
            sprite = spriteChanger('W',WIN);
            gameWin();

        } else {//game playing 


            if(key == 32){//spacebar code
                currentState = JUMPING;
                started = true; //remove start prompt
                sprite = spriteChanger('J',JUMPING); //jumping sprite

                while(marioY > floorHeight - 5){//check value is under jump precipice height
                    oldMarioX = marioX;
                    oldMarioY = marioY;
                    
                    if(marioX < COLS/2){
                        marioX++;
                    }
                    marioY--; //moving upwards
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
                        refresh();
                        quit = true;
                        gameOver();
                        endwin();
                        return 0;
                    }

                    /*if (marioX > COLS / 2)
                    {
                        cameraX = marioX - (COLS / 2);
                    }*/

                    screenX = marioX - cameraX;

                    clear(); //need this or hanging frames print

                    /* draw floor */
                    for(int i = 0; i < worldLength; i++)
                    {
                        int groundX = i - cameraX;

                        if(groundX >= 0 && groundX < COLS)
                        {
                            mvaddch(floorHeight, groundX, floor[i]);
                        }
                    }

                    screenX = marioX - cameraX;
                    
                    if(started == true){
                        for(int e = 0; e < numEnemies; e++){
                            if(enemies[e].moveCounterX < 3){
                                enemies[e].enemyX -= 1;
                                enemies[e].moveCounterX += 1;
                            } else if(enemies[e].moveCounterX > 3 && enemies[e].moveCounterX < 7){
                                enemies[e].enemyX += 2;
                                enemies[e].moveCounterX += 1;
                            } else {
                                enemies[e].moveCounterX = 0;
                            }
                            /*if(enemies[e].ascend == true && enemies[e].enemyY >= 16){//move up
                                
                                if(enemies[e].enemyY == 16){
                                    enemies[e].ascend = false;
                                }
                                enemies[e].enemyY -= 1;
                            } else if(enemies[e].ascend==false){
                                if(enemies[e].enemyY == floorHeight){
                                    enemies[e].ascend = true;
                                }
                                enemies[e].enemyY += 1;
                            }*/
                            
                        }
                    }
                    //draw values
                    drawEnemies(enemies, numEnemies, cameraX);
                    drawStars(stars, numStars, cameraX);

                    
                    if(stario == true){
                        drawMario(true, marioY, screenX, sprite);
                    } else{
                        drawMario(false, marioY, screenX, sprite);
                    }

                    refresh();
                    napms(50);
                }

                while(marioY < floorHeight){//check character until touchdown
                    
                    oldMarioX = marioX;
                    oldMarioY = marioY;

                    if(marioX < COLS/2){
                        marioX++;
                    }
                    marioY++;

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
                        refresh();
                        quit = true;
                        gameOver();
                        endwin();
                        return 0;
                    }

                    /*if (marioX > COLS / 2){
                        cameraX = marioX - (COLS / 2);
                    }*/

                    screenX = marioX - cameraX;

                    flushinp();
                    clear();

                    /* draw floor */
                    for(int i = 0; i < worldLength; i++)
                    {
                        int groundX = i - cameraX;

                        if(groundX >= 0 && groundX < COLS)
                        {
                            mvaddch(floorHeight, groundX, floor[i]);
                        }
                    }
                    screenX = marioX - cameraX;
                    if(started == true){
                        for(int e = 0; e < numEnemies; e++){
                            if(enemies[e].moveCounterX < 3){
                                enemies[e].enemyX -= 1;
                                enemies[e].moveCounterX += 1;
                            } else if(enemies[e].moveCounterX > 3 && enemies[e].moveCounterX < 7){
                                enemies[e].enemyX += 2;
                                enemies[e].moveCounterX += 1;
                            } else {
                                enemies[e].moveCounterX = 0;
                            }
                            /*if(enemies[e].ascend == true && enemies[e].enemyY >= 16){//move up
                                
                                if(enemies[e].enemyY == 16){
                                    enemies[e].ascend = false;
                                }
                                enemies[e].enemyY -= 1;
                            } else if(enemies[e].ascend==false){
                                if(enemies[e].enemyY == floorHeight){
                                    enemies[e].ascend = true;
                                }
                                enemies[e].enemyY += 1;
                            }*/
                            
                        }
                    }

                    drawEnemies(enemies, numEnemies, cameraX);
                    drawStars(stars, numStars, cameraX);

                    if(stario == true){
                        drawMario(true, marioY, screenX, sprite);
                    } else{
                        drawMario(false, marioY, screenX, sprite);
                    }

                    refresh();
                    napms(50);
                }

                if(marioY == floorHeight){
                    currentState = RUNNING;
                }

            } else if(currentState == RUNNING){
                sprite = spriteChanger('M',RUNNING);
                oldMarioX = marioX;
                oldMarioY = marioY;

                marioX++;
            } else {
                sprite = spriteChanger('M',IDLE);
            }
        }

        if(marioX == worldLength){
            mvprintw(0,worldLength,"END");
        }
        
        clear();

        
        //mvprintw(1,0,"Stars Obtained%d", starObtained);

        //TODO:this if statement doesn't work but the printing of the castle is good once called
        int castleWorldX = worldLength;
        int castleScreenX = castleWorldX - cameraX;

        if(castleScreenX >= 0 && castleScreenX < COLS)
        {
            drawCastle(castleScreenX);
        }

        //print all and refresh for new camera location
        mvprintw(2,0,"World Length%d", worldLength);
        //holes
        int holeX = 12;
        /* draw floor */
        for(int i = 0; i < worldLength; i++)
        {
            int groundX = i - cameraX;

            if(groundX >= 0 && groundX < COLS)
            {
                mvaddch(floorHeight, groundX, floor[i]);
            }
        }

        //starX = starX - cameraX; //TODO: double check this when other environmentals are added
        if (marioX > COLS / 2){
            cameraX = marioX - (COLS / 2);
        }

        screenX = marioX - cameraX;

        if(started == true){
            for(int e = 0; e < numEnemies; e++){
                if(enemies[e].moveCounterX < 3){
                    enemies[e].enemyX -= 1;
                    enemies[e].moveCounterX += 1;
                } else if(enemies[e].moveCounterX > 3 && enemies[e].moveCounterX < 7){
                    enemies[e].enemyX += 2;
                    enemies[e].moveCounterX += 1;
                } else {
                    enemies[e].moveCounterX = 0;
                }
                /*if(enemies[e].ascend == true && enemies[e].enemyY >= 16){//move up
                    
                    if(enemies[e].enemyY == 16){
                        enemies[e].ascend = false;
                    }
                    enemies[e].enemyY -= 1;
                } else if(enemies[e].ascend==false){
                    if(enemies[e].enemyY == floorHeight){
                        enemies[e].ascend = true;
                    }
                    enemies[e].enemyY += 1;
                }*/
                
            }
        }

        drawEnemies(enemies, numEnemies, cameraX);
        drawStars(stars, numStars, cameraX);

        if(stario == true){
            drawMario(true, marioY, screenX, sprite);
        } else{
            drawMario(false, marioY, screenX, sprite);
        }

        mvprintw(0,10, "Press space to start");
        
        refresh();//refreshes the frame
        napms(100);//changes the frames per second(higher number means slower change)
    }
}

void drawGround(){
    
    /* draw floor */
    for(int i = 0; i < worldLength; i++)
    {
        int groundX = i - cameraX;

        if(groundX >= 0 && groundX < COLS)
        {
            //mvaddch(floorHeight, groundX, floor[i]);
        }
    }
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
            mvprintw(enemies[e].enemyY - 1, screenEnemyX, "(%d,%d)", enemies[e].enemyX, enemies[e].enemyY);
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
    
}

void drawCastleBuffer(int y, int x, const char *line){

    for(int i = 0; line[i] != '\0'; i++){
        int drawX = x + i;

        if(drawX < 0)
            continue;

        if(drawX >= COLS)
            break;

        mvaddch(y, drawX, line[i]);
    }

}

void drawCastle(int screenX){

    drawCastleBuffer(floorHeight - 14, screenX, "               |\\");
    drawCastleBuffer(floorHeight - 13, screenX,"               |/");
    drawCastleBuffer(floorHeight - 12, screenX,"               |");
    drawCastleBuffer(floorHeight - 11, screenX,"              / \\");
    drawCastleBuffer(floorHeight - 10, screenX,"             /   \\");
    drawCastleBuffer(floorHeight - 9, screenX,"            | { } |");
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

int collisionChecker(struct enemy enemies[], int numEnemies, int holes[])
{
    for(int e = 0; e < numEnemies; e++)
    {
        int ex = enemies[e].enemyX;
        int ey = enemies[e].enemyY;

        int minX = (int)fmin(oldMarioX, marioX);
        int maxX = (int)fmax(oldMarioX, marioX);

        int minY = (int)fmin(oldMarioY, marioY);
        int maxY = (int)fmax(oldMarioY, marioY);

        if(ex >= minX &&
           ex <= maxX &&
           ey >= minY &&
           ey <= maxY)
        {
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
    napms(3000); //keep this for now but may end up prompting for a new level
}

void gameWin(){
    //TODO: add game win screen
}

char spriteChanger(char spriteVal, GameState currentState){
    return spriteVal;
}
