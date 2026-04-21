#include <TerrainLogic.cpp>

zone* mapa(int h, int w);

zone* llenar_mapa(zone* mundo);

zone* lineal_terrain(zone* mundo);

zone* arround_terrain(zone* mundo);

zone* cuadro_terrain(zone* mundo, int x, int y, int h, int w);

zone* alg_cuadro_terrain(zone* mundo, int x, int y, int h, int w);

zone* orilla(zone* mundo);

zone* rellenar_v2(zone* mundo, int x, int y);

zone* llenar_planta(zone* mundo);

zone* new_zone(zone* mundo, int h, int w);


zone* reset(zone* mundo);