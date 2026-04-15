#include <REGX52.H>
#include "oled.h"
#include "delay.h"
#include "Buzzer.h"

#define Key1 P3_0	//对应第二个按键，原为P3_1对应向左，后为了操作习惯改变宏定义使之变为向右
#define Key2 P3_1
#define Key3 P3_2
#define Key4 P3_3

unsigned char player_x = 1;
unsigned char player_y = 1;
unsigned char game_win = 0;

#define GOAL_X 14
#define GOAL_Y 6

// 迷宫定义：每一行用16个数字表示（0=路，1=墙），该函数用于移动点的判断，以及迷宫绘制/重绘的判断
unsigned char is_wall(unsigned char x, unsigned char y)
{
    // 边界
    if(x == 0 || x == 15 || y == 0 || y == 7) return 1;
    
    // 行1 (y=1): █路路路█路路路路路█路路路路█
    if(y == 1) {
        if(x == 1 || x == 2 || x == 3) return 0;
        if(x == 5 || x == 6 || x == 7 || x == 8 || x == 9) return 0;
        if(x == 11 || x == 12 || x == 13 || x == 14) return 0;
        return 1;
    }
    
    // 行2 (y=2): ███路█路███路█路██路█
    if(y == 2) {
        if(x == 3) return 0;
        if(x == 5) return 0;
        if(x == 9) return 0;
        if(x == 11) return 0;
        if(x == 14) return 0;
        return 1;
    }
    
    // 行3 (y=3): █路路路█路█路路路█路█路路█
    if(y == 3) {
        if(x == 1 || x == 2 || x == 3) return 0;
        if(x == 5) return 0;
        if(x == 7 || x == 8 || x == 9) return 0;
        if(x == 11) return 0;
        if(x == 13 || x == 14) return 0;
        return 1;
    }
    
    // 行4 (y=4): █路███路█路███路█路███
    if(y == 4) {
        if(x == 1) return 0;
        if(x == 5) return 0;
        if(x == 7) return 0;
        if(x == 11) return 0;
        if(x == 13) return 0;
        return 1;
    }
    
    // 行5 (y=5): █路路路路路█路路路路路█路路█
    if(y == 5) {
        if(x == 1 || x == 2 || x == 3 || x == 4 || x == 5) return 0;
        if(x == 7 || x == 8 || x == 9 || x == 10 || x == 11) return 0;
        if(x == 13 || x == 14) return 0;
        return 1;
    }
    
    // 行6 (y=6): ████路███路█████路路█
    if(y == 6) {
        if(x == 4) return 0;
        if(x == 8) return 0;
        //if(x == 12) return 0;
        if(x == 14) return 0;
        return 1;
    }
    
    return 0;
}

// 画一个格子
void draw_block(unsigned char grid_x, unsigned char grid_y, unsigned char is_wall_flag)
{
    unsigned char start_x = grid_x * 8;
    unsigned char start_y = grid_y * 8;
    unsigned char page = start_y / 8;
    unsigned char i;
    
    for(i = 0; i < 8; i++)
    {
        oled_setpos(start_x + i, page);
        if(is_wall_flag)
            oled_data(0xFF);
        else
            oled_data(0x00);
    }
}

// 画终点
void draw_goal(void)
{
    unsigned char start_x = GOAL_X * 8;
    unsigned char start_y = GOAL_Y * 8;
    unsigned char page, mask;
    unsigned char i, j;
    
    for(j = 0; j < 8; j++)
    {
        page = (start_y + j) / 8;
        mask = (start_y + j) % 8;
        oled_setpos(start_x, page);
        
        for(i = 0; i < 8; i++)
        {
            if((i + j) % 2 == 0)
                oled_data(1 << mask);
            else
                oled_data(0x00);
        }
    }
}

// 画玩家
void draw_player(void)
{
    unsigned char start_x = player_x * 8;
    unsigned char start_y = player_y * 8;
    unsigned char page = start_y / 8;
    unsigned char mask = start_y % 8;
    unsigned char i;
    
    for(i = 0; i < 8; i++)
    {
        oled_setpos(start_x + i, page);
        oled_data(1 << mask);
    }
}

// 清除玩家
void clear_player(void)
{
    unsigned char start_x = player_x * 8;
    unsigned char start_y = player_y * 8;
    unsigned char page = start_y / 8;
    unsigned char i;
    
    for(i = 0; i < 8; i++)
    {
        oled_setpos(start_x + i, page);
        oled_data(0x00);
    }
}

// 重绘整个画面
void redraw_all(void)
{
    unsigned char i, j;
    
    oled_clear();
    
    for(i = 0; i < 8; i++)
    {
        for(j = 0; j < 16; j++)
        {
            if(is_wall(j, i))
                draw_block(j, i, 1);
        }
    }
    
    draw_goal();
    draw_player();
}

// 胜利处理
void win_game(void)
{
    game_win = 1;
    
    Buzzer_Time(200);
    Delay_ms(100);
    Buzzer_Time(200);
    Delay_ms(100);
    Buzzer_Time(400);
    
    oled_clear();
    oled_showstring(40, 2, "WIN!", 16);
    
    while(1);
}

// 移动
void move_player(unsigned char new_x, unsigned char new_y)
{
    if(game_win) return;
    if(new_x >= 16 || new_y >= 8) return;
    if(is_wall(new_x, new_y)) return;
    
    clear_player();
    
    player_x = new_x;
    player_y = new_y;
    
    if(player_x == GOAL_X && player_y == GOAL_Y)
    {
        win_game();
        return;
    }
    
    draw_player();
}

// 按键处理
void handle_key(void)
{
    if(Key1 == 0)
    {
        Delay_ms(20);
        while(Key1 == 0);
        Delay_ms(20);
        move_player(player_x + 1, player_y);
    }
    else if(Key2 == 0)
    {
        Delay_ms(20);
        while(Key2 == 0);
        Delay_ms(20);
        move_player(player_x - 1, player_y);
    }
    else if(Key3 == 0)
    {
        Delay_ms(20);
        while(Key3 == 0);
        Delay_ms(20);
        move_player(player_x, player_y - 1);
    }
    else if(Key4 == 0)
    {
        Delay_ms(20);
        while(Key4 == 0);
        Delay_ms(20);
        move_player(player_x, player_y + 1);
    }
}

void main()
{
    oled_init();
    redraw_all();
    
    while(1)
    {
        handle_key();
    }
}