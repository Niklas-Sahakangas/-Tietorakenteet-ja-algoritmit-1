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

    beacons_.emplace(id, move(beacon));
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
    return x->second.coord_;
}

Color Datastructures::get_color(BeaconID id)
{
    auto x = beacons_.find(id);
    if (x == beacons_.end())
        return NO_COLOR;
    return x->second.color_;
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
    vector<pair<int, BeaconID>> brightness_vector;
    brightness_vector.reserve(beacons_.size());
    for (auto [id, data] : beacons_) brightness_vector.emplace_back(data.brightness_, id);

    sort(brightness_vector.begin(), brightness_vector.end());
    vector<BeaconID> out;
    out.reserve(brightness_vector.size());
    for (auto [brightness, id] : brightness_vector) out.push_back(id);
    return out;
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
       sort(names.begin(), names.end());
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
    lightsources.reserve(beacons_.size());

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
    static unordered_map<BeaconID, vector<BeaconID>> memory;

    auto memory_it = memory.find(id);
    if(memory_it != memory.end()){return memory_it->second;}

    auto it = beacons_.find(id);
    if (it == beacons_.end()) {
        return {NO_BEACON};
    }

    vector<BeaconID> longest_path = {id};

    if (it == beacons_.end()){return {NO_BEACON};}

    const auto& current_beacon = it->second;

    for (BeaconID previous_id : current_beacon.lightbeam_in_) {
        vector<BeaconID> way = path_inbeam_longest(previous_id);


        if (!way.empty() and way[0] != NO_BEACON and
            way.size() + 1 > longest_path.size()) {

            longest_path = way;
            longest_path.push_back(id);
        }

    }
    memory[id] = longest_path;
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
    if(xpoint1 == xpoint2){return false;}
    auto it = fibers_.find(xpoint1);


    if (it != fibers_.end()) {
        for (const auto& p : it->second) {
            if (p.first == xpoint2) return false;
        }
    }

    // Lisätään molemmat suunnat xpoint1 -> xpoint2 ja xpoint2 -> xpoint1
    fibers_[xpoint1].push_back({xpoint2, cost});
    fibers_[xpoint2].push_back({xpoint1, cost});

    return true;
}

std::vector<Coord> Datastructures::all_xpoints()
{
    vector<Coord> end_of_fibers;

    for (auto [point_from, data] : fibers_){
        end_of_fibers.push_back(point_from);
    }

    return end_of_fibers;
}

std::vector<std::pair<Coord, Cost> > Datastructures::get_fibres_from(Coord xpoint)
{
    auto it = fibers_.find(xpoint);
    if (it == fibers_.end()) {
        return {};
    }

    auto out = it->second;

    sort(out.begin(), out.end(),
              [](const auto& a, const auto& b) {
                  return a.first < b.first;
              });

    return out;
}

std::vector<std::pair<Coord, Coord> > Datastructures::all_fibres()
{

    vector<pair<Coord,Coord>> fibers_in_order;

    for (const auto& [point_from, data] : fibers_) {
            for (const auto& edge : data){
                Coord point_to = edge.first;

                if (point_from < point_to) {
                    fibers_in_order.emplace_back(point_from, point_to);
                } else {
                    fibers_in_order.emplace_back(point_to, point_from);
                }
            }
        }

    sort(fibers_in_order.begin(), fibers_in_order.end());

    auto duplicates = unique(fibers_in_order.begin(), fibers_in_order.end());

    fibers_in_order.erase(duplicates, fibers_in_order.end());

    return fibers_in_order;
}

bool Datastructures::remove_fibre(Coord xpoint1, Coord xpoint2)
{
    auto it1 = fibers_.find(xpoint1);
    auto it2 = fibers_.find(xpoint2);

    if (it1 == fibers_.end()) return false;

    if (it2 == fibers_.end()) return false;

    auto& fibres_vec1 = it1->second;
    auto& fibres_vec2 = it2->second;

    auto vec_it1 = fibres_vec1.begin();
    bool found1 = false;

    while (vec_it1 != fibres_vec1.end()) {
        if (vec_it1->first == xpoint2) {
            vec_it1 = fibres_vec1.erase(vec_it1);
            found1 = true;
            break;
        }
        ++vec_it1;
    }

    if (!found1) {
        return false;
    }

    auto vec_it2 = fibres_vec2.begin();

    while (vec_it2 != fibres_vec2.end()) {
        if (vec_it2->first == xpoint1) {
            vec_it2 = fibres_vec2.erase(vec_it2);
            break;
        }
        ++vec_it2;
    }

    if (fibres_vec1.empty()) {
        fibers_.erase(it1);
    }

    if (fibres_vec2.empty()) {
        fibers_.erase(it2);
    }

    return true;
}

void Datastructures::clear_fibres()
{
    fibers_.clear();
}

std::vector<std::pair<Coord, Cost> > Datastructures::route_any(Coord fromxpoint, Coord toxpoint)
{
    static unordered_set<Coord, CoordHash> visited;
    static vector<pair<Coord, Cost>> current_path;
    vector<pair<Coord, Cost>> result;

    if (current_path.empty()) {
        current_path.push_back({fromxpoint, 0});
        visited.insert(fromxpoint);
    }

    Coord current = current_path.back().first;

    // Mikäli saavutetaan haluttu tavoite palautetaan reitti
    if (current == toxpoint) {
        result = current_path;
        visited.clear();
        current_path.clear();
        return result;
    }

    auto it = fibers_.find(current);
    if (it != fibers_.end()) {
        for (const auto& route : it->second) {
            Coord next = route.first;
            Cost cost = route.second;

            if (visited.count(next)) continue;

            // Lisätään uusi piste reittiin
            Cost new_cost = current_path.back().second + cost;
            current_path.push_back({next, new_cost});
            visited.insert(next);

            // Etsitään rekursiivisesti
            result = route_any(fromxpoint, toxpoint);
            if (!result.empty()) {
                return result;
            }

            current_path.pop_back();
            visited.erase(next);
        }
    }

    return {};
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_least_xpoints(Coord fromxpoint, Coord toxpoint)
{
    if (fromxpoint == toxpoint)                   return{{fromxpoint,0}};
    if (fibers_.find(fromxpoint)==fibers_.end())  return{};
    if (fibers_.find(toxpoint)==fibers_.end())    return{};

    unordered_map<Coord, pair<Coord, Cost>, CoordHash> parent;
    unordered_set<Coord,CoordHash> visited;
    queue<Coord> q;

    bool found = false;
    parent[fromxpoint] = {fromxpoint, 0};
    q.push(fromxpoint);

    while(!q.empty()){
        Coord u = q.front();
        q.pop();

        if (u == toxpoint){
            found = true;
            break;
        }

        auto it = fibers_.find(u);
        if (it == fibers_.end()) continue;

        for(const auto& data : it->second){

            Coord coord1 = data.first;
            Cost  cost1  = data.second;

            if(visited.find(coord1) == visited.end()){
                visited.insert(coord1);
                parent[coord1] = {u,cost1};

                if (coord1 == toxpoint){
                    found = true;
                }

                q.push(coord1);
            }
        }
    }

    if (!found) return {};

    vector<pair<Coord, Cost>> shortest_route;
    Coord current = toxpoint;

    Cost total_cost = 0;

    while (current != fromxpoint){

        auto& [previous, cost] = parent[current];

        shortest_route.push_back({current,total_cost});

        total_cost = cost;

        current = previous;
    }
    shortest_route.push_back({fromxpoint,0});
    reverse(shortest_route.begin(), shortest_route.end());

    return shortest_route;
 }

std::vector<std::pair<Coord, Cost>> Datastructures::route_fastest(Coord fromxpoint, Coord toxpoint)
{
    if (fromxpoint == toxpoint) return {{fromxpoint, 0}};

    if (fibers_.find(fromxpoint) == fibers_.end() and fibers_.empty()) {
        return {};
    }

    struct PQueueEntry {
        Cost cost;
        Coord coord;
        bool operator>(const PQueueEntry& other) const {
            return cost > other.cost;
        }
    };

    unordered_map<Coord, Coord, CoordHash> parent;
    unordered_map<Coord, Cost, CoordHash> distance;
    priority_queue<PQueueEntry, vector<PQueueEntry>, greater<PQueueEntry>> Q;

    // Asetetaan alkuetäisyys
    distance[fromxpoint] = 0;
    Q.push({0, fromxpoint});

    bool found = false;

    while (!Q.empty()) {

        PQueueEntry current = Q.top();
        Q.pop();

        Cost current_distance = current.cost;
        Coord u = current.coord;

        if (distance.find(u) != distance.end() && current_distance > distance[u]) {
             continue;
        }

        if (u == toxpoint) {
            found = true;
            break;
        }

        auto it = fibers_.find(u);
        if (it != fibers_.end()) {
            for (const auto& edge : it->second) {
                Coord v = edge.first;
                Cost cost = edge.second;

                Cost new_distance = current_distance + cost;

                Cost old_distance;
                if (distance.find(v) == distance.end()) {
                    // Jos ei löydy kartasta, oletetaan ääretön arvo.
                    old_distance = numeric_limits<Cost>::max();
                } else {
                    old_distance = distance[v];
                }

                if (new_distance < old_distance) {
                    distance[v] = new_distance;
                    parent[v] = u;
                    Q.push({new_distance, v});
                }
            }
        }
    }

    if (!found) {
        return {};
    }

    std::vector<std::pair<Coord, Cost>> fastest_route;

    Coord current_coord = toxpoint;

    while(current_coord != fromxpoint){
        if (parent.find(current_coord) == parent.end()) {
            return {};
        }

        fastest_route.push_back({current_coord, distance[current_coord]});
        current_coord = parent[current_coord];
    }

    fastest_route.push_back({fromxpoint, 0});

    reverse(fastest_route.begin(), fastest_route.end());

    return fastest_route;
}

std::vector<Coord> Datastructures::route_fibre_cycle(Coord /*startxpoint*/)
{
    // Replace the line below with your implementation
    throw NotImplemented();
}
