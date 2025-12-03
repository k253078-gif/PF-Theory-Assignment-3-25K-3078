#include <stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) {

    if (fuel <= 0) {
        printf("Fuel exhausted at planet %d. Mission failed!\n", planet);
        return;
    }

    if (planet > totalPlanets) {
        printf("Mission completed successfully! Final Fuel = %d\n", fuel);
        return;
    }

    fuel -= consumption;

    fuel += recharge;

    if (planet % 4 == 0) {
        fuel += solarBonus;
        printf("Solar recharge at Planet %d! Bonus +%d fuel.\n", planet, solarBonus);
    }

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main() {
    int initialFuel, consumption, recharge, solarBonus, totalPlanets;

    printf("Enter initial fuel: ");
    scanf("%d", &initialFuel);

    printf("Enter fuel consumption per planet: ");
    scanf("%d", &consumption);

    printf("Enter gravitational recharge per planet: ");
    scanf("%d", &recharge);

    printf("Enter solar bonus every 4th planet: ");
    scanf("%d", &solarBonus);

    printf("Enter total number of planets: ");
    scanf("%d", &totalPlanets);

    printf("\n----- Spacecraft Fuel Tracking -----\n");
    calculateFuel(initialFuel, consumption, recharge, solarBonus, 1, totalPlanets);

    return 0;
}

