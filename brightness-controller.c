#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <dirent.h>
// function for screen brightness
void screen_brightness(){
    FILE *screenBrightness;
    FILE *screenMaxBrightness;
    int userInputScreen;
    int maxBrightness;
    
    screenBrightness = fopen("/sys/class/backlight/intel_backlight/brightness", "w");
    screenMaxBrightness = fopen("/sys/class/backlight/intel_backlight/max_brightness", "r");
    
    fscanf(screenMaxBrightness, "%d", &maxBrightness);
    fclose(screenMaxBrightness);
    
    printf("Please enter how much brightness to set for your screen: ");
    scanf("%d", &userInputScreen);
   
    int SCResult = round(((userInputScreen * 100) * 100) / maxBrightness);
    
    fprintf(screenBrightness, "%d", SCResult);
    fclose(screenBrightness);    
}

// function for keyboard brightness
void keyboard_brightness(){
    FILE *keyboardBrightness;
    FILE *keyboardMaxBrightness;
    int userInputKeyboard;
    int maxKBBrightness;

    keyboardBrightness = fopen("/sys/class/leds/samsung::kbd_backlight/brightness", "w");
    keyboardMaxBrightness = fopen("/sys/class/leds/samsung::kbd_backlight/max_brightness", "r");

    fscanf(keyboardMaxBrightness, "%d", &maxKBBrightness);
    fclose(keyboardMaxBrightness);

    printf("Please enter how much brightness to set for your keyboard: ");
    scanf("%d", &userInputKeyboard);

    int KBResult = round((userInputKeyboard * 100) * 100 / maxKBBrightness);

    fprintf(keyboardBrightness, "%d", KBResult);
    fclose(keyboardBrightness);
}

int main() {
    int userSelection;
    
    printf("Please select which brightness to edit. \n1 = Screen\n2 = keyboard\n");
    scanf("%d", &userSelection);

    if(userSelection == 1){
        screen_brightness();
    } else if(userSelection == 2){
        keyboard_brightness();
    } else{
        printf("Enter a valid number -_-");
    }
    return 0;
}  
