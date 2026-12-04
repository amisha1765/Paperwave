#include "all_declare.h"
#include "hydrangea_rgb565.h"
#include "smiley_rgb565.h"
#include "cherry_blossom_rgb565.h"
void tft_page_sel(){
    //tft_fill(0xFFFF); // Red screen
    tft_fill(BG_COL);
    tft_partial_image(cherry_blossom_image,429,479, 0, 319); //title
    tft_partial_image(cherry_blossom_image,10,209, 10, 154); //bottom left
    tft_partial_image(cherry_blossom_image,220, 419, 10, 154); //top left
    tft_partial_image(cherry_blossom_image,220, 419, 165, 309); //bottom right
    tft_partial_image(cherry_blossom_image,10, 209, 165, 309); //bottom right
}


volatile bool backtotop = false;
void tft_page_sel_2(){
    //tft_fill(0xFFFF); // Red screen
    backtotop = true;
    tft_fill(BG_COL);
    tft_partial_image(smiley_image,429,479, 0, 319); //title
    tft_partial_image(cherry_blossom_image,220, 419, 10, 154); //top left
}
void tft_av_show(int cover)
{
    tft_fill(BG_COL);

    // Book title
    if (cover == 1) {
        tft_partial_image(smiley_image, 429, 479, 0, 319);
    }
    else if (cover == 2) {
        tft_partial_image(hydrangea_image, 429, 479, 0, 319);
    }
    else if (cover == 3) {
        tft_partial_image(smiley_image, 429, 479, 0, 319);
    }
    else if (cover == 4) {
        tft_partial_image(cherry_blossom_image, 429, 479, 0, 319);
    }
    else if (cover == 5) {
        tft_partial_image(smiley_image, 429, 479, 0, 319);
    }

    // AV options
    tft_partial_image(cherry_blossom_image, 250, 310, 20, 299);
    tft_partial_image(cherry_blossom_image, 185, 245, 20, 299);
    tft_partial_image(cherry_blossom_image, 120, 180, 20, 299);
}

void tft_highlight_window(int x1, int x2, int y1, int y2, uint16_t col)
{
    // Top border
    tft_fill_window(x1, x2, y1, y1+2, col); // Top
    tft_fill_window(x1, x2, y2-2, y2, col); // Bottom
    tft_fill_window(x1, x1+2, y1, y2, col); // Left
    tft_fill_window(x2-2, x2, y1, y2, col); // Right
}
void tft_highlight_cover(int x){ //useless test function
    if(x==1){
        tft_page_sel();
        sleep_ms(50);
        tft_highlight_window(220, 419, 165, 309, BG_COL);
        tft_highlight_window(220, 419, 10, 154, HL_COL);
        sleep_ms(50);
    }
    else if (x==2){
        tft_highlight_window(220, 419, 10, 154, BG_COL);
        tft_highlight_window(10,209, 10, 154, BG_COL);
        sleep_ms(50);
        tft_highlight_window(220, 419, 165, 309, HL_COL);
    }
    else if (x==3){
        tft_highlight_window(220, 419, 165, 309, BG_COL);
        tft_highlight_window(10, 209, 165, 309, BG_COL);
        sleep_ms(50);
        tft_highlight_window(10,209, 10, 154, HL_COL);
    }
    else if (x==4){
        if(backtotop == true){
            tft_page_sel();
            backtotop = false;
        }
        tft_highlight_window(10,209, 10, 154, BG_COL);
        sleep_ms(50);
        tft_highlight_window(10, 209, 165, 309, HL_COL);
    }
    else if (x==5){
        tft_page_sel_2();
        sleep_ms(50);
        tft_highlight_window(220, 419, 10, 154, HL_COL);
        sleep_ms(500);
       // tft_av_show(1);
    }
}



void tft_highlight_av(int x)
{
    // Clear previous highlights
    tft_highlight_window(250, 310, 20, 299, BG_COL);
    tft_highlight_window(185, 245, 20, 299, BG_COL);
    tft_highlight_window(120, 180, 20, 299, BG_COL);

    // Highlight selected rectangle
    if (x == 1) {
        tft_highlight_window(250, 310, 20, 299, HL_COL);
    }
    else if (x == 2) {
        tft_highlight_window(185, 245, 20, 299, HL_COL);
    }
    else if (x == 3) {
        tft_highlight_window(120, 180, 20, 299, HL_COL);
    }
}

// void tft_av_sel(){
//     //tft_fill(0xFFFF); // Red screen
//     tft_fill(BG_COL);
//     tft_partial_image(smiley_image,429,479, 0, 319); //title of book
//     tft_partial_image(cherry_blossom_image, 140, 339, 10, 154);
//     tft_partial_image(cherry_blossom_image, 140, 339, 165, 309);
// }

void tft_audio_show(int cover)
{
    tft_fill(BG_COL);

    // Book title
    if (cover == 1) {
        
        tft_partial_image(smiley_image, 0, 479, 0, 319);
    }
    else if (cover == 2) {
        tft_partial_image(hydrangea_image, 0, 479, 0, 319);
    }
    else if (cover == 3) {
        tft_partial_image(smiley_image, 0, 479, 0, 319);
    }
    else if (cover == 4) {
        tft_partial_image(cherry_blossom_image, 0, 479, 0, 319);
    }
    else if (cover == 5) {
        tft_partial_image(smiley_image, 0, 479, 0, 319);
}
}