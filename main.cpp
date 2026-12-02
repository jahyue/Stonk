    #include <raylib.h>

    struct Company
    {
        float stock = 10.0f;
        float companyValue = 100000.0f;
        float revenue = 100.0f;
        float cash = 5000.0f;
        int level = 1;
    };
    void DrawStatboxes(Company *corp){
        DrawRectangleRoundedLines({10, 25, 230, 110}, 0.3, 8, GREEN);
        DrawRectangleRoundedLines({10, 145, 230, 110}, 0.3, 8, GREEN);
        DrawRectangleRoundedLines({10, 265, 230, 120}, 0.3, 8, GREEN);
        DrawText("Stock Price:", 25, 55, 16, LIGHTGRAY);
        DrawText(TextFormat("$%.2f", corp->stock) ,25, 76,  28, GREEN);
        DrawText("Company Value:", 25, 176, 16, LIGHTGRAY);
        DrawText(TextFormat("$%.2f", corp->companyValue) ,25, 196,  28, GREEN);
        DrawText("Cash:", 25, 301, 16, LIGHTGRAY);
        DrawText(TextFormat("$%.2f", corp->cash) ,25, 321,  28, GREEN);
    }
    void DrawGraph(float *Prices, int pricecount, float minPrice, float maxPrice, float bottomChart, float topChart){
        DrawText("Stock Price Graph", 275, 40, 16, LIGHTGRAY);
        DrawRectangleRoundedLines({255, 25, 535, 360}, 0.1, 8, GREEN);

        for (int i = 0; i < pricecount; i++)
        {
            float x1 = 300 + (i * 50);
            float x2 = 300 + ((i + 1) * 50);
            float y1, y2;
            if (maxPrice == minPrice)
            {
                y1 = (bottomChart + topChart )/2;
                y2 = (bottomChart + topChart )/2;
                
            }else{
                y1 = bottomChart - ((Prices[i] - minPrice) / (maxPrice - minPrice)) * (bottomChart - topChart);
                y2 = bottomChart - ((Prices[i + 1] - minPrice) / (maxPrice - minPrice)) * (bottomChart - topChart);
            }

            DrawLine(x1, y1, x2, y2, GREEN);
        }
    }
    void DrawUpgrades(Company *corp){
        DrawRectangleRoundedLines({10, 400, 780, 180}, 0.1, 8, GREEN);
        DrawText("Upgrades:", 25, 415, 16, LIGHTGRAY);
        DrawRectangleRoundedLines({23, 435, 250, 135}, 0.2, 8, GREEN);
        DrawRectangleRoundedLines({277, 435, 250, 135}, 0.2, 8, GREEN);
        DrawRectangleRoundedLines({531, 435, 250, 135}, 0.2, 8, GREEN);
    }

    int main()
    {
        Company Corpo;
        float Prices[10];
        float StockTimer = 0.0f;
        float RevenueTimer = 0.0f;
        float previousValue = Corpo.stock;
        float difference = 0.0f;
        int pricecount = 0;
        float maxPrice = Corpo.stock;
        float minPrice = Corpo.stock;
        Prices[pricecount] = Corpo.stock;
        float bottomChart =375;
        float topChart = 85;
        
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
                maxPrice = Prices[0];
                minPrice = Prices[0];
                for (int i = 0; i < pricecount + 1; i++)
                    {
                        if(minPrice > Prices[i]){
                            minPrice = Prices[i];
                        }
                        if(maxPrice < Prices[i]){
                            maxPrice = Prices[i];
                        }
                    }
                
                

                
            }
            if (RevenueTimer >= 10)
                {
                    RevenueTimer -= 10;
                    Corpo.cash += Corpo.revenue;
                }

            DrawStatboxes(&Corpo);
            DrawUpgrades(&Corpo);
            DrawGraph(Prices, pricecount, minPrice, maxPrice, bottomChart, topChart);
            EndDrawing();
        }
        CloseWindow();
        return 0;
    }
