#include <iostream>
#include <cassert>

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

bool isValidMoisture(Moisture moisture)
{
    return moisture >= limits::MinValidMoisture && moisture <= limits::MaxValidMoisture;
}

bool isKnownAction(int action_code)
{
    return action_code >= 0 && action_code <= 4;
}

ActionError validateAction(Action action, ValveState state, Moisture moisture)
{
    switch (action) {
        case Action::Exit:
        case Action::Status:
        case Action::CloseValve:
            return ActionError::None;

        case Action::OpenValve:
            if (state == ValveState::Open) {
                return ActionError::ValveAlreadyOpen;
            }
            if (moisture >= limits::MaxMoistureForOpen) {
                return ActionError::MoistureTooHighForOpen;
            }
            return ActionError::None;

        case Action::PulseWater:
            if (state == ValveState::Open) {
                return ActionError::ValveAlreadyOpen;
            }
            if (moisture < limits::MaxMoistureForPulse) {
                return ActionError::None;
            }
            return ActionError::MoistureTooHighForPulse;
        default:
            return ActionError::None;
    }
}

Moisture g_moisture{0};
bool g_valveOpen{false};
int g_operations{0};
Liters g_waterUsed{0};

void tests()
{
    assert(isValidMoisture(0) == true);
    assert(isValidMoisture(100) == true);
    assert(isValidMoisture(-1) == false);
    assert(isValidMoisture(101) == false);
    assert(isKnownAction(0) == true);
    assert(isKnownAction(4) == true);
    assert(isKnownAction(5) == false);
}

int main()
{
    tests();
    std::cout << "Moisture: ";
    if (!(std::cin >> g_moisture))
    {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (!isValidMoisture(g_moisture))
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

        if (!isKnownAction(raw_code))
        {
            std::cout << "Unknown action\n";
            continue;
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
    }

    std::cout << "Operations: " << g_operations << "\n";
    std::cout << "Total water: " << g_waterUsed << " L\n";
    return 0;
}
