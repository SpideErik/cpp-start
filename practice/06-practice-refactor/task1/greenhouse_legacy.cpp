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

ValveState nextValveState(Action action, ValveState state)
{
    // Т.к. сюда попадаем после проверки, то реально состояние меняют две команды
    switch (action)
    {
        case Action::OpenValve:
            return ValveState::Open;
        case Action::CloseValve:
            return ValveState::Closed;
        default:
            return state;
    }
}

Moisture nextMoisture(Action action, Moisture moisture)
{
    // Т.к. сюда попадаем после проверки, то влажность меняет только полив
    if (action == Action::PulseWater) {
        moisture += limits::IncMoisturePulse;
        if (moisture > limits::MaxValidMoisture)
        {
            moisture = limits::MaxValidMoisture;
        }
    }
    return moisture;
}

Liters nextWaterUsed(Action action, Liters liters)
{
    // Т.к. сюда попадаем после проверки, то расход меняет только полив
    if (action == Action::PulseWater) {
        liters += limits::IncWhaterPulse;
    }
    return liters;
}

void printActionError(ActionError err, Action action)
{
    switch (err) {
        case ActionError::MoistureTooHighForOpen:
            std::cout << "Open denied\n";
            return;
        case ActionError::ValveAlreadyOpen:
            // в задании не отличить ошибку для открытия и импульса без команды
            if (action == Action::OpenValve) {
                std::cout << "Open denied\n";
            } else {
                std::cout << "Pulse denied\n";
            }
            return;
        case ActionError::MoistureTooHighForPulse:
            std::cout << "Pulse denied\n";
            return;
        default:
            /// TODO: unknonw error
            return;
    }
}

void printActionResult(Action code)
{
    switch (code) {
        case Action::Status:
            std::cout << "Status\n";
            return;
        case Action::OpenValve:
            std::cout << "Valve opened\n";
            return;
        case Action::CloseValve:
            std::cout << "Valve closed\n";
            return;
        case Action::PulseWater:
            std::cout << "Pulse completed\n";
            return;
        default:
            return;
    }
}

void printTelemetry(ValveState state, Moisture moisture, Liters liters)
{
    std::cout << "Valve open: " << (state == ValveState::Open) << "\n";
    std::cout << "Moisture: " << moisture << "%\n";
    std::cout << "Water used: " << liters << " L\n";
}

ExitCode runController(Moisture initialMoisture)
{
    Moisture moisture = initialMoisture;
    ValveState valveState{ValveState::Closed};
    int operations{0};
    Liters waterUsed{0};

    if (!isValidMoisture(moisture))
    {
        std::cout << "Invalid moisture\n";
        return ExitCode::InvalidMoisture;
    }

    std::cout << std::boolalpha;
    while (operations < limits::ActionsLimit)
    {
        int raw_code{0};
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> raw_code))
        {
            std::cout << "Input error\n";
            return ExitCode::InputError;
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

        ActionError err = validateAction(code, valveState, moisture);
        if (err == ActionError::None) {
            valveState = nextValveState(code, valveState);
            moisture = nextMoisture(code, moisture);
            waterUsed = nextWaterUsed(code, waterUsed);
            printActionResult(code);
            ++operations;
            printTelemetry(valveState, moisture, waterUsed);
        } else {
            printActionError(err, code);
        }
    }

    std::cout << "Operations: " << operations << "\n";
    std::cout << "Total water: " << waterUsed << " L\n";
    return ExitCode::Ok;
}

void tests()
{
    assert(isValidMoisture(0) == true);
    assert(isValidMoisture(100) == true);
    assert(isValidMoisture(-1) == false);
    assert(isValidMoisture(101) == false);
    assert(isKnownAction(0) == true);
    assert(isKnownAction(4) == true);
    assert(isKnownAction(5) == false);
    assert(validateAction(Action::OpenValve, ValveState::Closed, 59) == ActionError::None);
    assert(validateAction(Action::OpenValve, ValveState::Closed, 60) == ActionError::MoistureTooHighForOpen);
    assert(validateAction(Action::OpenValve, ValveState::Open, 70) == ActionError::ValveAlreadyOpen);
    assert(validateAction(Action::PulseWater, ValveState::Closed, 84) == ActionError::None);
    assert(validateAction(Action::PulseWater, ValveState::Closed, 85) == ActionError::MoistureTooHighForPulse);
    assert(validateAction(Action::PulseWater, ValveState::Open, 90) == ActionError::ValveAlreadyOpen);
    assert(nextValveState(Action::OpenValve, ValveState::Closed) == ValveState::Open);
    assert(nextValveState(Action::CloseValve, ValveState::Open) == ValveState::Closed);
    assert(nextMoisture(Action::PulseWater, 40) == 60);
    assert(nextMoisture(Action::PulseWater, 84) == 100);
    assert(nextWaterUsed(Action::PulseWater, 0) == 5);
    assert(nextWaterUsed(Action::OpenValve, 10) == 10);
}

int main()
{
    
    tests();
    
    Moisture initMoisture;

    std::cout << "Moisture: ";
    if (!(std::cin >> initMoisture))
    {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    
    return static_cast<int>(runController(initMoisture));
}
