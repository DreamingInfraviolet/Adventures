#ifndef MATHDRAK
#define MATHDRAK


const long double pi = acos (-1.0L);

inline long double RadiansToDegrees (long double x) {return (x * 180 / pi);}
inline long double DegreesToRadians (long double x) {return (x * pi / 180);}


inline long double sine (long double a) {return  ((sin (DegreesToRadians(a))));}
inline long double asine (long double a) {return  RadiansToDegrees((asin (a)));}

//inline long double sinx (long double a) {return  (sin ((a * pi / 180))) * (180 / pi);}
//inline long double asinx (long double a) {return  (asin ((a * pi / 180))) * (180 / pi);}

inline long double cosine (long double a) {return  ((cos (DegreesToRadians(a))));}
inline long double acosine (long double a) {return  RadiansToDegrees((acos (a)));}

//inline long double cosx (long double a) {return  (cos ((a * pi / 180))) * (180 / pi);}
//inline long double acosx (long double a) {return  (acos ((a * pi / 180))) * (180 / pi);}

inline long double tangent (long double a) {return  ((tan (DegreesToRadians(a))));}
inline long double atangent (long double a) {return  RadiansToDegrees((atan (a)));}

//inline long double tanx (long double a) {return  ((tan ((a * pi / 180))) * (180/pi);}
//inline long double atanx (long double a) {return  (atan ((a * pi / 180))) * (180 / pi);}

#endif