#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <math.h>

#include <stdlib.h>

#define WIDTH 1000
#define HEIGHT 750

#define TITLE "Ping Pong"

#define PI 3.14159265358979323846
#define BALL_RADIUS 10
#define STEP_ANGLE (1*PI/180)

#define BAR_LENGTH 0.25*WIDTH
#define BAR_BREADTH 15
#define BAR_MARGIN 10

#define BAR_SPEED 20

#define BALL_ANGLE PI/4
#define BALL_SPEED 10

#define DX  BALL_SPEED*cos(BALL_ANGLE)
#define DY  BALL_SPEED*sin(BALL_ANGLE)

struct Point{
    double x;
    double y;
};

const int N = 3600;

struct Point BallPoints[3600];
struct Point BallBorder[360];


double p1_bar_x = (WIDTH-BAR_LENGTH)/2;
double p1_bar_y = BAR_MARGIN;

double p2_bar_x = (WIDTH-BAR_LENGTH)/2;
double p2_bar_y = HEIGHT-BAR_BREADTH-BAR_MARGIN;

bool p1 = 0;
bool p2 = 0;

bool ball_initialised = 0;

double dx = DX;
double dy = DY;

double ball_centre_x = WIDTH/2;
double ball_centre_y = HEIGHT/2;

bool isRunning = 1;

bool starting_delay = 1;

int flip_sign_dx = 0;
int flip_sign_dy = 0;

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

void bottom_bar(struct Game * game){
    SDL_FRect bar = {p2_bar_x, p2_bar_y, BAR_LENGTH, BAR_BREADTH};

    SDL_SetRenderDrawColor(game -> renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(game -> renderer, &bar);

    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
    SDL_RenderRect(game->renderer, &bar);
}

void top_bar(struct Game * game){
    SDL_FRect bar = {p1_bar_x, p1_bar_y, BAR_LENGTH, BAR_BREADTH};

    SDL_SetRenderDrawColor(game -> renderer, 255, 0, 0, 255);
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
    }

    for (int j=0; j<360-1; j++){
	SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
	SDL_RenderLine(game->renderer, BallBorder[j].x, BallBorder[j].y, BallBorder[j+1].x, BallBorder[j+1].y);
    }
}

void GAME(struct Game * game){
    if (!ball_initialised) {
	ball(game, BallPoints, ball_centre_x, ball_centre_y, BALL_RADIUS);

	ball_initialised = 1;
    }

    else {
       	if ((ball_centre_y + BALL_RADIUS > HEIGHT && ++p1) || (ball_centre_y < BALL_RADIUS && ++p2)) isRunning = 0;

    	if (ball_centre_x + dx > WIDTH - BALL_RADIUS) { dx = WIDTH - BALL_RADIUS - ball_centre_x; flip_sign_dx = (flip_sign_dx+1)%2;}
    	else if (ball_centre_x + dx < BALL_RADIUS) { dx = BALL_RADIUS - ball_centre_x; flip_sign_dx = (flip_sign_dx+1)%2;}

    	if (((ball_centre_y + dy > p2_bar_y - BALL_RADIUS) && (ball_centre_x >= p2_bar_x && ball_centre_x <= p2_bar_x + BAR_LENGTH))) {dy = p2_bar_y - BALL_RADIUS- ball_centre_y; flip_sign_dy = (flip_sign_dy+1)%2;}
    	else if (((ball_centre_y + dy < p1_bar_y + BAR_BREADTH + BALL_RADIUS) && (ball_centre_x >= p1_bar_x && ball_centre_x <= p1_bar_x + BAR_LENGTH))) {dy = ball_centre_y - BALL_RADIUS - p1_bar_y - BAR_BREADTH; flip_sign_dy = (flip_sign_dy+1)%2;}

    	for (int i=0; i<N; i++){
    	    BallPoints[i].x += dx;
    	    BallPoints[i].y += dy;
    	}
    	for (int j=0; j<360; j++){
    	    BallBorder[j].x += dx;
    	    BallBorder[j].y += dy;
	}

	ball_centre_x += dx;
	ball_centre_y += dy;

    }
    SDL_SetRenderDrawColor(game->renderer, 10, 10, 12, 255);
    SDL_RenderClear(game->renderer);

    top_bar(game);
    bottom_bar(game);

    DisplayBall(game, N);

    SDL_RenderPresent(game->renderer);

    dx = DX*pow(-1, flip_sign_dx);
    dy = DY*pow(-1, flip_sign_dy);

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
    const bool* state = SDL_GetKeyboardState(NULL);

    while (isRunning){
        if (state[SDL_SCANCODE_A]) {
            if (p1_bar_x - BAR_SPEED > 0) p1_bar_x -= BAR_SPEED;
      		else p1_bar_x = 0;
        }
        if (state[SDL_SCANCODE_D]) {
            if (p1_bar_x + BAR_SPEED + BAR_LENGTH < WIDTH) p1_bar_x += BAR_SPEED;
      		else p1_bar_x = WIDTH-BAR_LENGTH;
        }

        if (state[SDL_SCANCODE_LEFT]) {
            if (p2_bar_x - BAR_SPEED > 0) p2_bar_x -= BAR_SPEED;
      		else p2_bar_x = 0;
        }
        if (state[SDL_SCANCODE_RIGHT]) {
            if (p2_bar_x + BAR_SPEED + BAR_LENGTH < WIDTH) p2_bar_x += BAR_SPEED;
      		else p2_bar_x = WIDTH-BAR_LENGTH;
        }

    	while (SDL_PollEvent(&event)){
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

    int winner = p1 ? 1 : 2;
    printf("\n\n\n\t\tPlayer %d WON!!\n\n\n", winner);

    return 0;
}
