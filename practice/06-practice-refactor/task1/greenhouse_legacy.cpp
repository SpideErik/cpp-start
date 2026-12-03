#include <iostream>

using Moisture = int;
using Liters = int;

//  0 – выход, 1 – статус, 2 – открыть клапан, 3 – закрыть клапан, 4 – импульсный полив
enum class Action {
    Exit,
    Status,
    OpenValve,
    CloseValve,
    PulseWater,
};

enum class ValveState: bool {
    Closed,
    Open
};

enum class ActionError {
    None,
    ValveAlreadyOpen, 
    MoistureTooHighForOpen, 
    MoistureTooHighForPulse
};

enum class ExitCode {
    Ok,
    InputError,
    InvalidMoisture,
};

namespace limits {
    constexpr Moisture MinValidMoisture{0};
    constexpr Moisture MaxValidMoisture{100};
    constexpr Moisture MaxMoistureForOpen{60};
    constexpr Moisture MaxMoistureForPulse{85};
    constexpr Moisture IncMoisturePulse{20};
    constexpr Liters IncWhaterPulse{5};
    constexpr int ActionsLimit{8};
    
};

Moisture g_moisture{0};
bool g_valveOpen{false};
int g_operations{0};
Liters g_waterUsed{0};

int main()
{
    std::cout << "Moisture: ";
    if (!(std::cin >> g_moisture))
    {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (g_moisture < limits::MinValidMoisture || g_moisture > limits::MaxValidMoisture)
    {
        std::cout << "Invalid moisture\n";
        return static_cast<int>(ExitCode::InvalidMoisture);
    }

    std::cout << std::boolalpha;
    while (g_operations < limits::ActionsLimit)
    {
        int raw_code{0};
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> raw_code))
        {
            std::cout << "Input error\n";
            return static_cast<int>(ExitCode::InputError);
        }

        Action code = static_cast<Action>(raw_code);

        if (code == Action::Exit)
        {
            break;
        }
        else if (code == Action::Status)
        {
            ++g_operations;
            std::cout << "Status\n";
            std::cout << "Valve open: " << g_valveOpen << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (code == Action::OpenValve)
        {
            if (g_valveOpen)
            {
                std::cout << "Open denied\n";
            }
            else if (g_moisture >= limits::MaxMoistureForOpen)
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
        else if (code == Action::CloseValve)
        {
            g_valveOpen = false;
            ++g_operations;
            std::cout << "Valve closed\n";
            std::cout << "Valve open: " << g_valveOpen << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (code == Action::PulseWater)
        {
            if (g_valveOpen)
            {
                std::cout << "Pulse denied\n";
            }
            else if (g_moisture >= limits::MaxMoistureForPulse)
            {
                std::cout << "Pulse denied\n";
            }
            else
            {
                g_moisture += limits::IncMoisturePulse;
                if (g_moisture > limits::MaxValidMoisture)
                {
                    g_moisture = limits::MaxValidMoisture;
                }
                g_waterUsed += limits::IncWhaterPulse;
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
