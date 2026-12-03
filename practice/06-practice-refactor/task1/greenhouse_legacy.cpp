#include <iostream>

int g_moisture{0};
bool g_valveOpen{false};
int g_operations{0};
int g_waterUsed{0};

int main()
{
    std::cout << "Moisture: ";
    if (!(std::cin >> g_moisture))
    {
        std::cout << "Input error\n";
        return 1;
    }
    if (g_moisture < 0 || g_moisture > 100)
    {
        std::cout << "Invalid moisture\n";
        return 2;
    }

    std::cout << std::boolalpha;
    while (g_operations < 8)
    {
        int code{0};
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> code))
        {
            std::cout << "Input error\n";
            return 1;
        }

        if (code == 0)
        {
            break;
        }
        else if (code == 1)
        {
            ++g_operations;
            std::cout << "Status\n";
            std::cout << "Valve open: " << g_valveOpen << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (code == 2)
        {
            if (g_valveOpen)
            {
                std::cout << "Open denied\n";
            }
            else if (g_moisture >= 60)
            {
                std::cout << "Open denied\n";
            }
            else
            {
                g_valveOpen = true;
                ++g_operations;
                std::cout << "Valve opened\n";
                std::cout << "Valve open: " << g_valveOpen << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
        else if (code == 3)
        {
            g_valveOpen = false;
            ++g_operations;
            std::cout << "Valve closed\n";
            std::cout << "Valve open: " << g_valveOpen << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (code == 4)
        {
            if (g_valveOpen)
            {
                std::cout << "Pulse denied\n";
            }
            else if (g_moisture >= 85)
            {
                std::cout << "Pulse denied\n";
            }
            else
            {
                g_moisture += 20;
                if (g_moisture > 100)
                {
                    g_moisture = 100;
                }
                g_waterUsed += 5;
                ++g_operations;
                std::cout << "Pulse completed\n";
                std::cout << "Valve open: " << g_valveOpen << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
        else
        {
            std::cout << "Unknown action\n";
        }
    }

    std::cout << "Operations: " << g_operations << "\n";
    std::cout << "Total water: " << g_waterUsed << " L\n";
    return 0;
}
