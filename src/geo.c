#include "geo.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double grausParaRadianos(double graus) { return graus * M_PI / 180.0; }

double haversine(double lat1, double lon1, double lat2, double lon2) {
  double phi1 = grausParaRadianos(lat1);
  double phi2 = grausParaRadianos(lat2);
  double dPhi = phi2 - phi1;
  double dLambda = grausParaRadianos(lon2) - grausParaRadianos(lon1);

  double sinPhi = sin(dPhi / 2.0);
  double sinLambda = sin(dLambda / 2.0);
  double a = sinPhi * sinPhi + cos(phi1) * cos(phi2) * sinLambda * sinLambda;
  double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

  return RAIO_TERRA_KM * c;
}
