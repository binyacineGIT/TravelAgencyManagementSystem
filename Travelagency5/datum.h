#ifndef DATUM_H
#define DATUM_H
class Datum{
public:
    // Konstruktoren
    Datum();
    Datum(int t, int m, int j);
    Datum(const Datum&);  //Kopierkonstruktor fuer Demozwecke

    //Operatoren
    Datum& operator++();
    Datum operator++(int);


    void setDatum(int t, int m, int j);
    void setzeAktuellesDatum();
    int GetJahr() const { return jahr;}
    int GetMonat() const { return monat;}
    int GetTag() const { return tag;}

private:
    int tag, monat, jahr;
};
bool istGueltigesDatum(int t, int m, int j);
bool istSchaltjahr(int jahr);
inline bool operator <(const Datum&a , const Datum&b){
    if(a.GetJahr()<b.GetJahr()){
        return true;
    }else if(a.GetJahr() == b.GetJahr()){
        if(a.GetMonat()<b.GetMonat()){
            return true;
        }else if(a.GetMonat() == b.GetMonat()){
            if(a.GetTag() <b.GetTag()){
                return true;
            }
        }
    }
    return false;
};
#endif // DATUM_H
