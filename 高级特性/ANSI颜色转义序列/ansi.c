#include <stdio.h>

void print_gradient_bar(int width, int height)
{
    int r_start = 255, g_start = 255, b_start = 255;
    int r_end = 0, g_end = 207, b_end = 229;

    for (int j = 0; j <= height; j++)
    {
        for (int i = 0; i <= width; i++)
        {
            float ratio = (float)i / width;
            int r = (1 - ratio) * r_start + ratio * r_end;
            int g = (1 - ratio) * g_start + ratio * g_end;
            int b = (1 - ratio) * b_start + ratio * b_end;
            printf("\033[38;2;%d;%d;%dm█", r, g, b);
        }
        printf("\033[0m\n");
    }
}

int main() {
    // printf("\033[38;2;255;255;0mHello World!\n\033[0m");
    
    print_gradient_bar(20, 3);

    return 0;
}
