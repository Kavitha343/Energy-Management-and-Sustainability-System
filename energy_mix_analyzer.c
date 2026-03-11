#include <stdio.h>
#include <string.h>

typedef struct {
    int solar_cb;
    int battery_cb;
    int grid_cb;
    char status_msg[50];
} SwitchgearState;

void display_sustainability_report(float mix, float carbon_saved) {
    printf("\n--- SUSTAINABILITY ADVISORY ---");
    printf("\nCurrent Renewable Mix: %.1f%%", mix);
    
    if (mix >= 100.0) {
        printf("\nTarget Achieved: Net-Zero Carbon Footprint.");
    } else {
        printf("\nOptimization Goal: Increase Renewable input by %.2f kW to eliminate Grid reliance.", carbon_saved);
        printf("\nStrategy: Shift non-essential loads or increase Battery capacity.");
    }
    printf("\n-------------------------------\n");
}

void automation_logic(float load, float solar, float batt_soc) {
    SwitchgearState state;
    float batt_kw = (batt_soc / 100.0) * 500.0; // 500kW Max Capacity
    float solar_used = 0, batt_used = 0, grid_used = 0;

    // 1. Prioritize Solar
    if (solar >= load) {
        solar_used = load;
        state.solar_cb = 1; state.battery_cb = 0; state.grid_cb = 0;
        strcpy(state.status_msg, "MAX SUSTAINABILITY: 100% Solar");
    } 
    // 2. Solar + Battery (Green Mix)
    else if ((solar + batt_kw) >= load) {
        solar_used = solar;
        batt_used = load - solar;
        state.solar_cb = 1; state.battery_cb = 1; state.grid_cb = 0;
        strcpy(state.status_msg, "SUSTAINABLE HYBRID: 100% Renewable");
    } 
    // 3. Grid Supplement (Carbon Impact)
    else {
        solar_used = solar;
        batt_used = batt_kw;
        grid_used = load - (solar + batt_kw);
        state.solar_cb = 1; state.battery_cb = 1; state.grid_cb = 1;
        strcpy(state.status_msg, "LOW SUSTAINABILITY: Grid Assisted");
    }

    float mix_ratio = ((solar_used + batt_used) / load) * 100;

    // Output Calculations
    printf("\n[OPERATIONAL CALCULATIONS]");
    printf("\n- Demand: %.2f kW", load);
    printf("\n- Supply: [Solar: %.2f kW] + [Battery: %.2f kW] + [Grid: %.2f kW]", solar_used, batt_used, grid_used);
    
    // Physical Status
    printf("\n\n[SWITCHGEAR STATUS]");
    printf("\nSolar VCB:   %s", state.solar_cb ? "CLOSED [ON]" : "OPEN [OFF]");
    printf("\nBattery VCB: %s", state.battery_cb ? "CLOSED [ON]" : "OPEN [OFF]");
    printf("\nGrid VCB:    %s", state.grid_cb ? "CLOSED [ON]" : "OPEN [OFF]");
    printf("\nMode:        %s", state.status_msg);

    display_sustainability_report(mix_ratio, grid_used);
}

int main() {
    float solar, batt;
    float load = 450.0; // Hardcoded example load, or can be user input

    printf("--- SUBSTATION CARBON OPTIMIZER ---\n");
    printf("Enter Current Solar Generation (kW): ");
    scanf("%f", &solar);
    printf("Enter Current Battery SOC (%%): ");
    scanf("%f", &batt);

    automation_logic(load, solar, batt);

    return 0;
}