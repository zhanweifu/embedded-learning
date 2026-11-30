#include<stdio.h>
void led_on (){
    printf("led_on\n");
}
void led_off (){
    printf("led_off\n");
}
void beep (){
    printf("beep\n");
}
void reset (){
    printf("reset\n");
}

static void (*const table[4])(void) = {led_on, led_off, beep, reset};

static const int table_len = sizeof(table)/sizeof(table[0]);

void dispatch(int cmd){
    if (cmd < 0 || cmd >= table_len) { printf("bad cmd\n"); return; }
    table[cmd]();
}

int main(void){
    
    for (int i = -1; i <= table_len; i++) dispatch(i);
}