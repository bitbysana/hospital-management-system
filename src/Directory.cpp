#include "Directory.hpp"

#include <map>

namespace {

using Names = std::array<std::string, 3>;
using Schedule = std::array<std::array<Slot, 3>, 3>;

const Schedule GENERAL = {{
    {{{"4:30pm", "Wednesday", "8/July/2023", 12}, {"7:00pm", "Monday", "7/July/2023", 20}, {"11:00am", "Thursday", "9/July/2023", 30}}},
    {{{"5:30pm", "Saturday", "8/July/2023", 22}, {"6:00pm", "Friday", "17/July/2023", 25}, {"8:00am", "Sunday", "17/July/2023", 34}}},
    {{{"6:00pm", "Monday", "8/July/2023", 43}, {"9:00am", "Thursday", "12/July/2023", 10}, {"10:00am", "Sunday", "16/July/2023", 2}}},
}};

const std::map<std::string, Schedule> SCHEDULES = {
    {"Dentist", {{
        {{{"4:30pm", "Saturday", "8/May/2022", 12}, {"7:00pm", "Monday", "7/May/2022", 20}, {"11:00am", "Thursday", "9/May/2022", 30}}},
        {{{"5:30pm", "Saturday", "10/May/2022", 22}, {"6:00pm", "Friday", "11/May/2022", 25}, {"8:00am", "Sunday", "4/May/2022", 34}}},
        {{{"6:00pm", "Monday", "8/May/2022", 43}, {"9:00am", "Thursday", "12/May/2022", 10}, {"10:00am", "Sunday", "16/May/2022", 2}}},
    }}},
    {"Dermatologist", {{
        {{{"11:30pm", "Friday", "7/May/2022", 2}, {"8:00pm", "Monday", "8/May/2022", 3}, {"11:00am", "Thursday", "9/May/2022", 4}}},
        {{{"5:30pm", "Saturday", "10/May/2022", 4}, {"4:00pm", "Tuesday", "11/May/2022", 5}, {"7:00am", "Sunday", "12/May/2022", 6}}},
        {{{"8:00pm", "Monday", "12/May/2022", 6}, {"9:00am", "Thursday", "13/May/2022", 7}, {"11:00am", "Sunday", "14/May/2022", 56}}},
    }}},
    {"Cardiologist", {{
        {{{"8:30pm", "Saturday", "14/July/2023", 7}, {"7:00am", "Monday", "15/July/2023", 8}, {"12:00pm", "Wednesday", "16/July/2023", 44}}},
        {{{"5:30pm", "Saturday", "10/July/2023", 11}, {"9:00pm", "Friday", "11/July/2023", 12}, {"1:00am", "Sunday", "4/July/2023", 13}}},
        {{{"8:00pm", "Wednesday", "12/July/2023", 10}, {"9:00am", "Thursday", "9/July/2023", 11}, {"10:00am", "Friday", "16/July/2023", 12}}},
    }}},
    {"Gastroenterologist", {{
        {{{"6:30pm", "Saturday", "8/May/2023", 21}, {"7:00am", "Monday", "7/May/2023", 22}, {"10:00am", "Thursday", "9/May/2023", 23}}},
        {{{"5:30pm", "Tuesday", "10/July/2023", 25}, {"6:00pm", "Friday", "11/July/2023", 26}, {"8:00am", "Wednesday", "4/July/2023", 27}}},
        {{{"4:00pm", "Monday", "8/July/2023", 27}, {"8:00am", "Thursday", "12/July/2023", 28}, {"2:00pm", "Sunday", "16/July/2023", 29}}},
    }}},
    {"Neurologist", {{
        {{{"8:30pm", "Saturday", "8/July/2023", 31}, {"6:00pm", "Monday", "7/July/2023", 32}, {"8:00am", "Tuesday", "9/July/2023", 33}}},
        {{{"5:30pm", "Saturday", "10/July/2023", 36}, {"6:00pm", "Friday", "11/July/2023", 35}, {"8:00am", "Sunday", "15/July/2023", 34}}},
        {{{"6:00pm", "Monday", "8/July/2023", 34}, {"9:00am", "Thursday", "12/July/2023", 10}, {"10:00am", "Sunday", "16/July/2023", 2}}},
    }}},
};

const std::map<std::string, Names> DOCTORS = {
    {"Dentist", {"Sohail", "Ambreen", "Afia"}},
    {"Urologist", {"Hamza", "Farooq", "Aleena"}},
    {"Pediatrician", {"Hina", "Iqbal", "Abid"}},
    {"Gynecologist", {"Dua", "Noor", "Naila"}},
    {"Dermatologist", {"Samia", "Faria", "Amjad"}},
    {"Psychiatrist", {"Daniyal", "Aliyan", "Sana"}},
    {"Neurologist", {"Farhat", "Nasir", "Zohaib"}},
    {"Endocrinologist", {"Atif", "Tariq", "Nimra"}},
    {"Cardiologist", {"Sajad", "Waleed", "Hussain"}},
    {"Gastroenterologist", {"Nadeem", "Wajid", "Sonia"}},
};

const std::map<std::string, Names> ISLAMABAD_DOCTORS = {
    {"Pediatrician", {"Ali", "Iqbal", "Abid"}},
    {"Urologist", {"Amina", "Zahid", "Aleena"}},
    {"Gynecologist", {"Dua", "Simab", "Naila"}},
    {"Psychiatrist", {"Eman", "Haider", "Sobia"}},
    {"Endocrinologist", {"Kiran", "Afzal", "Shanza"}},
};

}

const std::vector<std::string>& Directory::cities() {
    static const std::vector<std::string> values = {
        "Lahore", "Karachi", "Islamabad", "Rawalpindi", "Multan",
    };

    return values;
}

const std::vector<std::string>& Directory::specialties() {
    static const std::vector<std::string> values = {
        "Dentist",      "Dermatologist", "Cardiologist", "Gastroenterologist", "Neurologist",
        "Gynecologist", "Pediatrician",  "Psychiatrist", "Urologist",          "Endocrinologist",
    };

    return values;
}

std::vector<Doctor> Directory::doctors(const std::string& city, const std::string& specialty) {
    const bool special = city == "Islamabad" && ISLAMABAD_DOCTORS.count(specialty) > 0;
    const Names& names = special ? ISLAMABAD_DOCTORS.at(specialty) : DOCTORS.at(specialty);

    const auto found = SCHEDULES.find(specialty);
    const Schedule& schedule = found == SCHEDULES.end() ? GENERAL : found->second;

    std::vector<Doctor> result;

    for (std::size_t i = 0; i < names.size(); ++i) {
        result.push_back({"Dr. " + names[i], schedule[i]});
    }

    return result;
}
