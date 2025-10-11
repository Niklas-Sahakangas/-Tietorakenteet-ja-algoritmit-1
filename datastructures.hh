// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <utility>
#include <limits>
#include <source_location>
#include <unordered_map>
#include <algorithm>
#include <unordered_set>
#include <queue>

using namespace std;


// Type for beacon IDs
using BeaconID = std::string;
using Name = std::string;

// Return value for cases where required beacon was not found
BeaconID const NO_BEACON= "--NO_BEACON--";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "-- NO_NAME --";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for color (RGB)
struct Color
{
    int r = NO_VALUE;
    int g = NO_VALUE;
    int b = NO_VALUE;
};

// Equality and non-equality comparisons for Colors
inline bool operator==(Color c1, Color c2) { return c1.r == c2.r && c1.g == c2.g && c1.b == c2.b; }
inline bool operator!=(Color c1, Color c2) { return !(c1==c2); }

// Return value for cases where color was not found
Color const NO_COLOR = {NO_VALUE, NO_VALUE, NO_VALUE};

// Type for light transmission cost (used only in the second assignment)
using Cost = int;

// Return value for cases where cost is unknown
Cost const NO_COST = NO_VALUE;

// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // A operations

    // Estimate of performance: O(1)
    // Short rationale for estimate: Funktion asymptoottinen tehokkuus
    // on O(1), koska STL-metodin emplace tehokkuus on 1.
    bool add_beacon(BeaconID id, Name const& name, Coord xy, Color color);

    // Estimate of performance:O(1)
    // Short rationale for estimate: Metodin size tehokkuus O(1).
    int beacon_count();

    // Estimate of performance: O(N)
    // Short rationale for estimate: Funktion tehokkuus on O(N), koska
    // metodi clear käy järjestyksessä tietorakenteen kaikki alkiot läpi ja
    // poistaa ne.
    void clear_beacons();

    // Estimate of performance: O(N)
    // Short rationale for estimate: Funktion tehokkuus on O(N), koska For-silmukka
    // käy läpi tietorakenteen kaikki alkiot. Triviaalitapaus, jossa tietorakenteen
    // koko on 1, tehokkuus olisi O(1).
    std::vector<BeaconID> all_beacons();

    // Estimate of performance: O(1)
    // Short rationale for estimate: Funktion tehokkuus on O(1), koska MAP-tietorakenteesta
    // haku on vakioaikainen.
    Name get_name(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Funktion tehokkuus on O(1), koska MAP-tietorakenteesta
    // haku on vakioaikainen.
    Coord get_coordinates(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Funktion tehokkuus on O(1), koska MAP-tietorakenteesta
    // haku on vakioaikainen.
    Color get_color(BeaconID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(N*Log(N))
    // Short rationale for estimate: For-silmukan tehokkuus on O(N) ja Sort metodin
    // tehokkuus O(N*Log(N)).
    std::vector<BeaconID> beacons_alphabetically();

    // Estimate of performance: O(N*Log(N))
    // Short rationale for estimate: For-silmukan tehokkuus on O(N) ja Sort metodin
    // tehokkuus O(N*Log(N)).
    std::vector<BeaconID> beacons_brightness_increasing();

    // Estimate of performance: O(N*Log(N))
    // Short rationale for estimate: Funktio kutsuu toista funktiota, jonka
    // tehokkuus on O(N*Log(N). Parhaassa tapauksessa vektori on tyhjä tai vektorissa on
    // yksi alkio, jolloin tehokkuus on O(1).
    BeaconID min_brightness();

    // Estimate of performance: O(N*Log(N))
    // Short rationale for estimate: Funktio kutsuu toista funktiota, jonka
    // tehokkuus on O(N*Log(N). Parhaassa tapauksessa vektori on tyhjä tai vektorissa on
    // yksi alkio, jolloin tehokkuus on O(1).
    BeaconID max_brightness();

    // Estimate of performance: O(N*Log(N))
    // Short rationale for estimate: For-silmukan tehokkuus on O(N) ja Sort metodin
    // tehokkuus O(N*Log(N)).
    std::vector<BeaconID> find_beacons(Name const& name);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Funktion find metodin käyttö, sekä uudelleennimeäminen
    // on vakioaikaista.
    bool change_beacon_name(BeaconID id, Name const& newname);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(1)
    // Short rationale for estimate: Funktiossa lisätään vakioajassa map tietorakenteeseen
    // dataa. Find metodin käyttö myös vakioaikaista.
    bool add_lightbeam(BeaconID sourceid, BeaconID targetid);

    // Estimate of performance:
    //   Ω:  Ω(n)
    //   O:  O(n log n))
    // Short rationale:
    //   Käydään koko unordered_map läpi (O(n)),
    //   ja lajitellaan löytyneet ID:t (O(k log k)).
    std::vector<BeaconID> get_lightsources(BeaconID id);

    // Estimate of performance:
    //   Ω(1)
    //   O(N)
    // Short rationale for estimate:
    //  Funktiossa etsitään vakioajassa alkiota tietorakenteessa. While-silmukka
    //  käy lineaarisesti läpi kaikki funktion alkiot joten tehokkuus O(N).
    std::vector<BeaconID> path_outbeam(BeaconID id);

    // B operations

    // Estimate of performance:
    //   O:  (V + E)
    // Short rationale for estimate:
    //  Funktio käyttää syvyys ensin hakualgoritmia. Funktio etsii pisimmän mahdollisen
    //  reitin rekursiivisesti ennen kuin siirtyy seuraavaan.
    std::vector<BeaconID> path_inbeam_longest(BeaconID id);

    // Estimate of performance:
    //   Ω:  Ω(1)
    //   O:  O(2 ^ n)
    // Short rationale for estimate:
    //  Funktiossa käytetään rekursiivista kutsua, joten tehokkuus on neliöllinen.
    //  Mikäli ei ole parent-child suhdetta funktion tehokkuus on vakio.
    Color total_color(BeaconID id);

    // Estimate of performance:
    //   Ω:  Ω(1)
    //   O:  O(n)
    // Short rationale for estimate:
    //  Funktion tehokkuus parhaimmassa tapauksessa on vakioaikainen. Duplikaattien
    //  tarkastuksessa kuitenkin huonoimmassa tapauksessa käydään tietorakenteen kaikki alkiot
    //  läpi jolloin tehokkuus on lineaarinen O(n).
    bool add_fibre(Coord xpoint1, Coord xpoint2, Cost cost);

    // Estimate of performance:
    //   Ω:  Ω(1)
    //   O:  O(n)
    // Short rationale for estimate:
    //  Parhaassa tapauksessa, jossa tietorakenteen suuruus on yksi on funktion tehokkuus vakio.
    //  Muuten funktio käy kaikki alkiot läpi ja siten tehokkuus on lineaarinen.
    std::vector<Coord> all_xpoints();

    // Estimate of performance:
    //   Ω:  Ω(1)
    //   O:  O(n log(n))
    // Short rationale for estimate:
    //  Parhaassa tapauksessa, jossa tietorakenteen suuruus on yksi on funktion tehokkuus vakio.
    //  Sort metodin tehokkuus on n log(n).
    std::vector<std::pair<Coord, Cost>> get_fibres_from(Coord xpoint);

    // Estimate of performance:
    //   Ω:  n log n
    //   O:  n log n
    // Short rationale for estimate:
    //  For-silmukka käy kaikki tietorakenteen alkiot läpi, joten tehokkuus on lineaarinen.
    //  sort metodin tehokkuus on n log(n) ja erase metodin käyttö on lineaarista.
    std::vector<std::pair<Coord, Coord>> all_fibres();

    // Estimate of performance:
    //   Ω:  1 + 1
    //   O:  n + n
    // Short rationale for estimate:
    //  Funktio käy läpi kaksi kertaa koko tietorakenteen ja etsii halutun alkion. Jos tietorakenteen
    // koko on yksi tai haluttu alkio on ensimmäinen. Tehokkuus on vakio, mutta muuten tehokkuus on
    // lineaarinen.
    bool remove_fibre(Coord xpoint1, Coord xpoint2);

    // Estimate of performance:
    //   Ω:  1
    //   O:  n
    // Short rationale for estimate:
    //  Clear metodin tehokkuus on n. Parhaassa tapauksessa tietorakenteen koko on 1.
    void clear_fibres();

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance:
    //   O:  V+E
    // Short rationale for estimate:
    //  Funktio noudattaa DFS-algoritmia, jonka tehokkuus on O(V+E).
    std::vector<std::pair<Coord, Cost>> route_any(Coord fromxpoint, Coord toxpoint);

    // C operations

    // Estimate of performance:
    //   Ω:  1
    //   O:  V+E
    // Short rationale for estimate:
    //  Funktio noudattaa BFS algoritmia, jonka tehokkuus on O(V+E).
    std::vector<std::pair<Coord, Cost>> route_least_xpoints(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance:
    //  O: V ^ 2
    // Short rationale for estimate:
    // Funktio noudattaa Dijkstra algoritmia, jonka tehokkuus on O(V²)
    std::vector<std::pair<Coord, Cost>> route_fastest(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance:
    // Short rationale for estimate:
    std::vector<Coord> route_fibre_cycle(Coord startxpoint);

    struct Beacon
    {
        Name name_;
        Coord coord_;
        Color color_;
        int brightness_;
        bool lightbeam_;
        BeaconID lightbeam_out_; // Mihin majakka näyttää valoa
        vector<BeaconID> lightbeam_in_;  // Mitkä majakat näyttävät valoa ko. majakalle
    };

    
private:
    // Explain below your rationale for choosing the data structures you use in this class.

    // Add stuff needed for your class implementation below
    
    // Beacon's basic information
    
    unordered_map<BeaconID, Beacon> beacons_;

    unordered_map<Coord, vector<pair<Coord, Cost>>, CoordHash> fibers_;

};

#endif // DATASTRUCTURES_HH
