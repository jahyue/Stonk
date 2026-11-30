#include <raylib.h>

struct Company
{
    float stock = 10.0f;
    float companyValue = 100000.0f;
    float revenue = 100.0f;
    float cash = 5000.0f;
    int level = 1;
};
int main()
{
    Company Corpo;
    float Prices[10];
    float StockTimer = 0.0f;
    float RevenueTimer = 0.0f;
    float previousValue = Corpo.stock;
    float difference = 0.0f;
    int pricecount = 0;
    Prices[pricecount] = Corpo.stock;
    InitWindow(800, 600, "STONK");
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        float dt = GetFrameTime();
        StockTimer += dt;
        RevenueTimer += dt;
        if (StockTimer >= 2)
        {
            StockTimer -= 2;
            
            if (pricecount == 9)
            {
                for (int i = 0; i < 10 - 1; i++)
                {
                    Prices[i] = Prices[i + 1];
                }
                pricecount = 9;
            }else{
                pricecount++;
            }
            Corpo.stock += (float)GetRandomValue(-200, 200) / 100.0f;
            if (Corpo.stock < 1)
            {
                Corpo.stock = 1;
            }
            difference = Corpo.stock - previousValue;
            previousValue = Corpo.stock;
            Corpo.companyValue += difference * 1000;
            Prices[pricecount] = Corpo.stock;
            
            

            
        }
        if (RevenueTimer >= 10)
            {
                RevenueTimer -= 10;
                Corpo.cash += Corpo.revenue;
            }
            
        DrawText(TextFormat("Stock Price: %.2f", Corpo.stock), 15, 45, 20, GREEN);
        DrawText(TextFormat("Company Value: %.2f", Corpo.companyValue), 15, 160, 20, GREEN);
        DrawText(TextFormat("Cash: %.2f", Corpo.cash), 15, 275, 20, GREEN);
        DrawRectangleRoundedLines({10, 10, 230, 100}, 0.3, 8, GREEN);
        DrawRectangleRoundedLines({10, 125, 230, 100}, 0.3, 8, GREEN);
        DrawRectangleRoundedLines({10, 240, 230, 100}, 0.3, 8, GREEN);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
