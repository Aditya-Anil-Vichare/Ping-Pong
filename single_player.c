#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <math.h>

#include <stdlib.h>

#define WIDTH 1000
#define HEIGHT 750

#define TITLE "Ping Pong"

struct Game{
    SDL_Window * window;
    SDL_Renderer * renderer;
};

bool game_init(struct Game * game){
    game -> window = SDL_CreateWindow(TITLE, WIDTH, HEIGHT, 0);
    if (!game->window){
	fprintf(stderr, "Error Creating Window: %s\n", SDL_GetError());
	return 0;
    }

    game -> renderer = SDL_CreateRenderer(game->window, 0);
    if (!game->renderer){
	fprintf(stderr, "Error Creating Renderer: %s\n", SDL_GetError());
	return 0;
    }

    return 1;
}

void EXIT(struct Game * game){
    if (game->renderer){
        SDL_DestroyRenderer(game->renderer);
	game -> renderer = NULL;
    }

    if (game->window){
        SDL_DestroyWindow(game->window);
	game -> window = NULL;
    }

    SDL_Quit();
}

#define PI 3.14159265358979323846
#define RADIUS 10
#define STEP_ANGLE (1*PI/180)

#define LENGTH 0.25*WIDTH
#define BREADTH 15

struct Point{
    double x;
    double y;
};

const int N = 3600;

struct Point BallPoints[3600];
struct Point BallBorder[360];

#define BOTTOM_MARGIN 10

double bar_x = (WIDTH-LENGTH)/2;
double bar_y = HEIGHT-BREADTH-BOTTOM_MARGIN;

#define BAR_SPEED 20

void bottom_bar(struct Game * game){
    SDL_FRect bar = {bar_x, bar_y, LENGTH, BREADTH};

    SDL_SetRenderDrawColor(game -> renderer, 250, 150, 40, 255);
    SDL_RenderFillRect(game -> renderer, &bar);

    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
    SDL_RenderRect(game->renderer, &bar);
}


void ball(struct Game * game, struct Point * Ball, int x, int y, double radius){
    //double step_angle = 1*PI/180; //1 degree
    int n = (double) 2*PI/STEP_ANGLE;

    double delta_x = 0;
    double delta_y = 0;

    for (int r=0; r<radius; r+=1){
	for (int i=0; i<n; i++){
	    delta_x = r*cos(i*STEP_ANGLE);
	    delta_y = r*sin(i*STEP_ANGLE);

	    BallPoints[(int)((double)n*r)+i].x = x + delta_x;
	    BallPoints[(int)((double)n*r)+i].y = y + delta_y;

	    if (r==radius-1){
		BallBorder[i].x = x + delta_x;
		BallBorder[i].y = y + delta_y;
	    }

	}
    }
}

void DisplayBall(struct Game * game, int n){



    for (int i=0; i<n-1; i++){

	SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 255);
	SDL_RenderLine(game->renderer, BallPoints[i].x, BallPoints[i].y, BallPoints[i+1].x, BallPoints[i+1].y);
//	printf("Yo\n");
    }

    for (int j=0; j<360-1; j++){
	SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
	SDL_RenderLine(game->renderer, BallBorder[j].x, BallBorder[j].y, BallBorder[j+1].x, BallBorder[j+1].y);
    }
}

bool ball_initialised = 0;

#define THETA PI/4
#define SPEED 7.5

#define DX  SPEED*cos(THETA)
#define DY  SPEED*sin(THETA)

double dx = DX;
double dy = DY;


double centre_x = WIDTH/2;
double centre_y = HEIGHT/2;

bool isRunning = 1;

bool starting_delay = 1;

int flip_dx = 0;
int flip_dy = 0;

void GAME(struct Game * game){
    if (!ball_initialised) {
	ball(game, BallPoints, centre_x, centre_y, RADIUS);

	ball_initialised = 1;
    }

    else {
	if (centre_y + RADIUS > HEIGHT) isRunning = 0;

	if (centre_x + dx > WIDTH - RADIUS) { dx = WIDTH - RADIUS - centre_x; flip_dx = (flip_dx+1)%2;}
	else if (centre_x + dx < RADIUS) { dx = RADIUS - centre_x; flip_dx = (flip_dx+1)%2;}

	if (((centre_y + dy > bar_y - RADIUS) && (centre_x >= bar_x && centre_x <= bar_x + LENGTH))) {dy = bar_y - RADIUS- centre_y; flip_dy = (flip_dy+1)%2;}
	else if (centre_y + dy < RADIUS) {dy = RADIUS - centre_y; flip_dy = (flip_dy+1)%2;}

	for (int i=0; i<N; i++){
	    BallPoints[i].x += dx;
	    BallPoints[i].y += dy;
	}
	for (int j=0; j<360; j++){
	    BallBorder[j].x += dx;
	    BallBorder[j].y += dy;
	}

	centre_x += dx;
	centre_y += dy;

	//if (centre_x == RADIUS || centre_x == WIDTH - RADIUS){printf("\n\nTouched Side Wall\n\n");}

	//if (centre_y == RADIUS){printf("\n\nTouched Upper Wall\n\n");}
	//if (centre_y == HEIGHT - RADIUS - BREADTH - BOTTOM_MARGIN){printf("\n\nTouched Bottom Bar Wall\n\n");}

    }
    SDL_SetRenderDrawColor(game->renderer, 30, 30, 36, 255);
    SDL_RenderClear(game->renderer);

    bottom_bar(game);

    DisplayBall(game, N);

    SDL_RenderPresent(game->renderer);

    dx = DX*pow(-1, flip_dx);
    dy = DY*pow(-1, flip_dy);

    if (starting_delay){
	SDL_Delay(1000);
	starting_delay = 0;
    }
}

int main(int argc, char *argv[]){
	(void)argc;
    (void)argv;

    system("clear");

    SDL_Delay(500);

    printf("\n\n\n\t\tGame Starts in 5 seconds!!\n");

    SDL_Delay(1000);

    system("clear");

    for (int cntdwn=5; cntdwn>0; cntdwn--){
	printf("\n\n\n\t\t\t%d\n", cntdwn);
	SDL_Delay(1000);
	system("clear");
    }

    printf("\n\n\n\t\tGame Started!!\n\n");

    SDL_Delay(500);

    struct Game game = {0};

    if (!game_init(&game)){
	return 1;
    }

    SDL_Event event;

    while (isRunning){
	while (SDL_PollEvent(&event)){
	    if (event.type == SDL_EVENT_KEY_DOWN) {
		if (event.key.key == SDLK_LEFT) {
		    if (bar_x - BAR_SPEED > 0) bar_x -= BAR_SPEED;
		    else bar_x = 0;
		}
		if (event.key.key == SDLK_RIGHT) {
		    if (bar_x + BAR_SPEED + LENGTH < WIDTH) bar_x += BAR_SPEED;
		    else bar_x = WIDTH-LENGTH;
		}
	    }


	    if (event.type == SDL_EVENT_QUIT){
		isRunning = 0;
	    }
	    else if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED){
		EXIT(&game);
		system("clear");
		printf("\n\n\n\t\tGame Closed\n\n");

		isRunning = 0;

		return 0;
	    }
	}

	GAME(&game);
	SDL_Delay(17);
    }

    EXIT(&game);
    system("clear");
    printf("\n\n\n\t\tYou Lost!!\n\n");

    return 0;
}
