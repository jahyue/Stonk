    #include <raylib.h>
    #include <fstream>
    #include <chrono>
    struct Company
    {
        float stock = 10.0f;
        float companyValue = 100000.0f;
        float revenue = 100.0f;
        float cash = 5000.0f;
    };
    
    struct Upgrade
    {
        int level = 0;
        float cost = 1000.0f;
        float effect = 1.0f;
    };
    void DrawStatboxes(Company *corp, float difference){
        DrawRectangleRoundedLines({10, 25, 230, 115}, 0.3, 8, GREEN);
        DrawRectangleRoundedLines({10, 145, 230, 110}, 0.3, 8, GREEN);
        DrawRectangleRoundedLines({10, 265, 230, 120}, 0.3, 8, GREEN);
        DrawText("Stock Price:", 25, 55, 16, LIGHTGRAY);
        if (difference < 0)
        {
            DrawText(TextFormat("$%.2f", difference) ,25, 105,  14, RED);
        }
        else if (difference > 0)
        {
            DrawText(TextFormat("$+%.2f", difference) ,25, 105,  14, GREEN);
        } else{
            DrawText(TextFormat("$%.2f", difference) ,25, 105,  14, GRAY);
        }
        
        DrawText(TextFormat("$%.2f", corp->stock) ,25, 76,  28, GREEN);

        DrawText("Company Value:", 25, 176, 16, LIGHTGRAY);
        DrawText(TextFormat("$%.2f", corp->companyValue) ,25, 196,  28, GREEN);
        DrawText("Cash:", 25, 301, 16, LIGHTGRAY);
        DrawText(TextFormat("$%.2f", corp->cash) ,25, 321,  28, GREEN);
    }
    void DrawGraph(float *Prices, int pricecount, float minPrice, float maxPrice, float bottomChart, float topChart, int marketMood){
        DrawText("Stock Price Graph", 275, 40, 16, LIGHTGRAY);
        DrawRectangleRoundedLines({255, 25, 535, 360}, 0.1, 8, GREEN);
        if (marketMood > 4)
                {
                    DrawText("Neutral", 710, 40, 16, LIGHTGRAY);
                    
                }else if (marketMood > 2)
                {
                    DrawText("Good", 710, 40, 16, GREEN);
                }else{
                    DrawText("Bad", 710, 40, 16, RED);
                }
        for (int i = 0; i < pricecount; i++)
        {
            float x1 = 275 + (i * 50);
            float x2 = 275 + ((i + 1) * 50);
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
    void DrawUpgrades(Company *corp , Upgrade *marketResearch, Upgrade *riskManagement, Upgrade *businessDevelopment, Vector2 mousePos){
        DrawRectangleRoundedLines({10, 400, 780, 180}, 0.1, 8, GREEN);
        DrawText("Upgrades:", 25, 415, 16, LIGHTGRAY);

        DrawRectangleRoundedLines({23, 435, 250, 135}, 0.2, 8, GREEN);
        DrawText("Market Research", 50, 450, 16, LIGHTGRAY);
        DrawText(TextFormat("Level: %d", marketResearch->level), 50, 470, 16, LIGHTGRAY);
        DrawText(TextFormat("Cost: $%.2f", marketResearch->cost), 50, 490, 16, LIGHTGRAY);
        DrawText(TextFormat("Bonus: +%.2f%%", (marketResearch->effect - 1) * 100), 50, 510, 16, LIGHTGRAY);
        if(CheckCollisionPointRec(mousePos, {23, 435, 250, 135}))
            {
                DrawRectangleRoundedLines({23, 435, 250, 135}, 0.2, 8, YELLOW);
            } 
        DrawRectangleRoundedLines({277, 435, 250, 135}, 0.2, 8, GREEN);
        DrawText("Risk Management", 300, 450, 16, LIGHTGRAY);
        DrawText(TextFormat("Level: %d", riskManagement->level), 300, 470, 16, LIGHTGRAY);
        DrawText(TextFormat("Cost: $%.2f", riskManagement->cost), 300, 490, 16, LIGHTGRAY);
        DrawText(TextFormat("Protection: %.2f%%", (1 - riskManagement->effect) * 100), 300, 510, 16, LIGHTGRAY);
if(CheckCollisionPointRec(mousePos, {277, 435, 250, 135}))
            {
                DrawRectangleRoundedLines({277, 435, 250, 135}, 0.2, 8, YELLOW);
            } 
        DrawRectangleRoundedLines({531, 435, 250, 135}, 0.2, 8, GREEN);
        DrawText("Business Development", 550, 450, 16, LIGHTGRAY);
        DrawText(TextFormat("Level: %d", businessDevelopment->level), 550, 470, 16, LIGHTGRAY);
        DrawText(TextFormat("Cost: $%.2f", businessDevelopment->cost), 550, 490, 16, LIGHTGRAY);
        DrawText(TextFormat("Growth: +%.2f%%", (businessDevelopment->effect - 1) * 100), 550, 510, 16, LIGHTGRAY);
        if(CheckCollisionPointRec(mousePos, {531, 435, 250, 135}))
            {
                DrawRectangleRoundedLines({531, 435, 250, 135}, 0.2, 8, YELLOW);
            } 
        
    }

    int main()
    {
        Company Corpo;
        std::ifstream loadFile("save.txt");
         Upgrade marketResearch;
        Upgrade riskManagement;
            Upgrade businessDevelopment;
        long long lastSavedTime = 0;
        long long elapsedTime = 0;
        if (loadFile.is_open())
        {
            loadFile >> Corpo.stock;
            loadFile >> Corpo.companyValue;
            loadFile >> Corpo.revenue;
            loadFile >> Corpo.cash;
            loadFile >> marketResearch.level;
            loadFile >> marketResearch.cost;
            loadFile >> marketResearch.effect;
            loadFile >> riskManagement.level;
            loadFile >> riskManagement.cost;
            loadFile >> riskManagement.effect;
            loadFile >> businessDevelopment.level;
            loadFile >> businessDevelopment.cost;
            loadFile >> businessDevelopment.effect;
            loadFile >> lastSavedTime;
            loadFile.close();
        }
        if (lastSavedTime > 0)
        {
            elapsedTime = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count() - lastSavedTime;
            int revenueIntervals = elapsedTime / 10;
            if(revenueIntervals > 720)
            {
                revenueIntervals = 720;
            }
            for (int i = 0; i < revenueIntervals; i++)
            {
                Corpo.cash += Corpo.revenue;
                Corpo.revenue += Corpo.companyValue * 0.001f * businessDevelopment.effect;
            }
        }
        
        float Prices[10];
        float StockTimer = 0.0f;
        float RevenueTimer = 0.0f;
        float EventTimer = 0.0f;
        int pricecount = 0;
        float maxPrice = Corpo.stock;
        float minPrice = Corpo.stock;
        Prices[pricecount] = Corpo.stock;
        float bottomChart =375;
        float prevPrice = Corpo.stock;
        float difference = 0;
        float topChart = 85;
        float marketSentiment = 0.0f;
        int marketMood = 0;
        InitWindow(800, 600, "STONK");
        SetTargetFPS(60);
        Vector2 mousePos;
        while (!WindowShouldClose())
        {
            mousePos = GetMousePosition();
            BeginDrawing();
            ClearBackground(BLACK);
            float dt = GetFrameTime();
            StockTimer += dt;
            RevenueTimer += dt;
            EventTimer += dt;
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
                float randomFluctuation = GetRandomValue(-50 , 50) / 100.0f;
                if(randomFluctuation < 0)
                {
                    randomFluctuation *= riskManagement.effect;
                }else{
                    randomFluctuation *= marketResearch.effect;
                }
                Corpo.stock += randomFluctuation + marketSentiment;
                if (Corpo.stock < 1)
                {
                    Corpo.stock = 1;
                }
        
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
                Corpo.companyValue = Corpo.stock * 10000.0f;
                difference = Corpo.stock - prevPrice;
                prevPrice = Corpo.stock;
                

                
            }
            if (RevenueTimer >= 10)
                {
                    marketMood = GetRandomValue(1,8);
                if (marketMood > 4)
                {
                    marketSentiment = 0.0f;
                    
                }else if (marketMood > 2)
                {
                    marketSentiment = Corpo.stock * 0.05f;
                }else{
                    marketSentiment = Corpo.stock * -0.05f;
                    
                }
                    RevenueTimer -= 10;
                    Corpo.cash += Corpo.revenue;
                    Corpo.revenue += Corpo.companyValue * 0.001f *businessDevelopment.effect;
              
                    ;
                }
            if (EventTimer >= 60)
                {
                    EventTimer -= 60;
                    int eventType = GetRandomValue(0, 100);
                    if (eventType == 0)
                    {
                        Corpo.revenue *= 1.1f;
                    }
                    else if (eventType == 1)
                    {
                        Corpo.revenue *= 0.9f;
                    }
                }
            DrawCircleV(mousePos, 20.0f, MAROON);
            
            DrawStatboxes(&Corpo, difference);
            if(CheckCollisionPointRec(mousePos, {23, 435, 250, 135}) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (Corpo.cash >= marketResearch.cost)
                {
                    Corpo.cash -= marketResearch.cost;
                    marketResearch.level++;
                    marketResearch.cost *= 1.5f;
                    marketResearch.effect *= 1.1f;
                }
            }
            if(CheckCollisionPointRec(mousePos, {277, 435, 250, 135}) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (Corpo.cash >= riskManagement.cost)
                {
                    Corpo.cash -= riskManagement.cost;
                    riskManagement.level++;
                    riskManagement.cost *= 1.5f;
                    riskManagement.effect *= 0.9f;
                }
            }
            if(CheckCollisionPointRec(mousePos, {531, 435, 250, 135}) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (Corpo.cash >= businessDevelopment.cost)
                {
                    Corpo.cash -= businessDevelopment.cost;
                    businessDevelopment.level++;
                    businessDevelopment.cost *= 1.5f;
                    businessDevelopment.effect *= 1.1f;
                }
            }
            DrawUpgrades(&Corpo, &marketResearch, &riskManagement, &businessDevelopment, mousePos);
            DrawGraph(Prices, pricecount, minPrice, maxPrice, bottomChart, topChart, marketMood);
            EndDrawing();
        }
        std::ofstream saveFile("save.txt");
        saveFile << Corpo.stock << std::endl;
        saveFile << Corpo.companyValue << std::endl;
        saveFile << Corpo.revenue << std::endl;
        saveFile << Corpo.cash << std::endl;
        saveFile << marketResearch.level << std::endl;
        saveFile << marketResearch.cost << std::endl;
        saveFile << marketResearch.effect << std::endl;
        saveFile << riskManagement.level << std::endl;
        saveFile << riskManagement.cost << std::endl;
        saveFile << riskManagement.effect << std::endl;
        saveFile << businessDevelopment.level << std::endl;
        saveFile << businessDevelopment.cost << std::endl;
        saveFile << businessDevelopment.effect << std::endl;
        auto currentTime= std::chrono::system_clock::now();
        saveFile << std::chrono::duration_cast<std::chrono::seconds>(currentTime.time_since_epoch()).count() << std::endl;
        saveFile.close();
        CloseWindow();
        return 0;
    }
