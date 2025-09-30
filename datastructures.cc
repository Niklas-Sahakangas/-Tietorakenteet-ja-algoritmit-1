// Datastructures.cc
#include <iostream>

#include "datastructures.hh"

#include <random>


using namespace std;

std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

// Modify the code below to implement the functionality of the class.
// Also remove comments from the parameter names when you implement
// an operation (Commenting out parameter name prevents compiler from
// warning about unused parameters on operations you haven't yet implemented.)

Datastructures::Datastructures()
{
    // Write any initialization you need here

}

Datastructures::~Datastructures()
{
    // Write any cleanup you need here

}

bool Datastructures::add_beacon(BeaconID id, const Name& name, Coord xy, Color color)
{
    // Tarkastetaan duplikaatit
    if (beacons_.find(id) != beacons_.end()){
        return false;
    }

    int brightness = 3*color.r+6*color.g+color.b; // Lasketaan kirkkaus

    Beacon beacon;

    beacon.name_ = name;
    beacon.coord_ = xy;
    beacon.color_ = color;
    beacon.brightness_ = brightness;
    beacon.lightbeam_ = false;

    beacons_.emplace(id, std::move(beacon));
    return true;
}

int Datastructures::beacon_count()
{
    return beacons_.size();
}

void Datastructures::clear_beacons()
{
    beacons_.clear();
}

std::vector<BeaconID> Datastructures::all_beacons()
{
    vector<BeaconID> wanted_beacons;
    wanted_beacons.reserve(beacons_.size());

    for (const auto& [key_id,beacons_data] : beacons_) {
        wanted_beacons.push_back(key_id);
    }

    return wanted_beacons;
}

Name Datastructures::get_name(BeaconID id)
{
    auto x = beacons_.find(id);
    if (x == beacons_.end())
        return NO_NAME;
    return x->second.name_;
}

Coord Datastructures::get_coordinates(BeaconID id)
{
    auto x = beacons_.find(id);
    if (x == beacons_.end())
        return NO_COORD;
    return beacons_.at(id).coord_;
}

Color Datastructures::get_color(BeaconID id)
{
    auto x = beacons_.find(id);
    if (x == beacons_.end())
        return NO_COLOR;
    return beacons_.at(id).color_;
}

std::vector<BeaconID> Datastructures::beacons_alphabetically()
{
    vector<std::pair<std::string, BeaconID>> beacons_names;
    beacons_names.reserve(beacons_.size());

    for (const auto& [id, data] : beacons_) {
        beacons_names.emplace_back(data.name_, id);
    }

    sort(beacons_names.begin(), beacons_names.end(),
              [](auto const& a, auto const& b) {
                return a.first < b.first;
                });

    vector<BeaconID> out;
    out.reserve(beacons_names.size());
    for (auto const& p : beacons_names) out.push_back(p.second);
    return out;
}

std::vector<BeaconID> Datastructures::beacons_brightness_increasing()
{
    vector<BeaconID> sorted_beacons;
    sorted_beacons.reserve(beacons_.size());

    for (const auto& [id, beacon_data] : beacons_) {
        sorted_beacons.push_back(id);
    }

    sort(sorted_beacons.begin(), sorted_beacons.end(),
        [this](const BeaconID& a, const BeaconID& b) {
            return beacons_.at(a).brightness_ < beacons_.at(b).brightness_;
        });

    return sorted_beacons;
}

BeaconID Datastructures::min_brightness()
{
    auto v = beacons_brightness_increasing();
    if (v.empty()) return NO_BEACON;
    return v.front();
}

BeaconID Datastructures::max_brightness()
{
    auto v = beacons_brightness_increasing();
    if (v.empty()) return NO_BEACON;
    return v.back();
}

std::vector<BeaconID> Datastructures::find_beacons(Name const& name)
{
    vector<BeaconID> names;

    for (auto const& [id, b] : beacons_) {
           if (b.name_ == name) names.push_back(id);
       }
       std::sort(names.begin(), names.end());
       return names;

}

bool Datastructures::change_beacon_name(BeaconID id, const Name& newname)
{
    auto it = beacons_.find(id);
    if (it == beacons_.end()) {
        return false;  // ei löytynyt
    }

    it->second.name_ = newname;
    return true;
}

bool Datastructures::add_lightbeam(BeaconID sourceid, BeaconID targetid)
{
    auto it_source = beacons_.find(sourceid);
    auto it_target = beacons_.find(targetid);

    if (it_source == beacons_.end() or it_target == beacons_.end() or
        sourceid == targetid or
        it_source->second.lightbeam_ == true){
        return false;
    }

    it_source->second.lightbeam_out_ = targetid;
    it_source->second.lightbeam_ = true;
    it_target->second.lightbeam_in_.push_back(sourceid);
        return true;
}

std::vector<BeaconID> Datastructures::get_lightsources(BeaconID id)
{
    if (beacons_.find(id) == beacons_.end()) {
        return vector<BeaconID>{ NO_BEACON };
    }

    vector<BeaconID> lightsources;
    lightsources.reserve(beacons_.size()); // varataan muisti

    for (auto [beacon_id,beacon_data] : beacons_){
        if (beacon_data.lightbeam_out_ == id){
            lightsources.push_back(beacon_id);
        }
    }

    sort(lightsources.begin(), lightsources.end());
    return lightsources;
}

std::vector<BeaconID> Datastructures::path_outbeam(BeaconID id)
{
    vector<BeaconID> Beacons_path;
    Beacons_path.reserve(beacons_.size());

    auto it = beacons_.find(id);

    if (it == beacons_.end()){return {NO_BEACON};}


    while (it != beacons_.end()) {
        Beacons_path.push_back(it->first);

        if (!it->second.lightbeam_) {
            break;
        }

        BeaconID next_id = it->second.lightbeam_out_;
        it = beacons_.find(next_id);
    }

    return Beacons_path;
}

std::vector<BeaconID> Datastructures::path_inbeam_longest(BeaconID id)
{

    vector<BeaconID> longest_path = {id};
    auto it = beacons_.find(id);

    if (it == beacons_.end()){return {NO_BEACON};}

    const auto& current_beacon = it->second;

    for (BeaconID previous_id : current_beacon.lightbeam_in_) {

        vector<BeaconID> inbeam_way = path_inbeam_longest(previous_id);

        if (inbeam_way.size() + 1 > longest_path.size()) {

            longest_path = inbeam_way;
            longest_path.push_back(id);
        }    }

    return longest_path;
}

Color Datastructures::total_color(BeaconID id)
{
    Color color;
    auto it = beacons_.find(id);

    int sum_r = it->second.color_.r;
    int sum_g = it->second.color_.g;
    int sum_b = it->second.color_.b;

    int divider = 1;

        for (BeaconID incoming_id : it->second.lightbeam_in_) {

            Color c = total_color(incoming_id);
            sum_r += c.r;
            sum_g += c.g;
            sum_b += c.b;
            ++divider;
        }

    color = {sum_r / divider, sum_g / divider, sum_b / divider};

    return color;
}

bool Datastructures::add_fibre(Coord xpoint1, Coord xpoint2, Cost cost)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

std::vector<Coord> Datastructures::all_xpoints()
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

std::vector<std::pair<Coord, Cost> > Datastructures::get_fibres_from(Coord /*xpoint*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

std::vector<std::pair<Coord, Coord> > Datastructures::all_fibres()
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

bool Datastructures::remove_fibre(Coord /*xpoint1*/, Coord /*xpoint2*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

void Datastructures::clear_fibres()
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

std::vector<std::pair<Coord, Cost> > Datastructures::route_any(Coord /*fromxpoint*/, Coord /*toxpoint*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_least_xpoints(Coord /*fromxpoint*/, Coord /*toxpoint*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_fastest(Coord /*fromxpoint*/, Coord /*toxpoint*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}

std::vector<Coord> Datastructures::route_fibre_cycle(Coord /*startxpoint*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}
