#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class CarChatbot {
private:
    map<string, vector<string>> cars;
    map<string, string> features;
    vector<string> dealers;
    string selected_car;

public:
    CarChatbot() {
        // Cars by budget
        cars["low"] = {"Tata Tiago", "Maruti Alto", "Hyundai i10"};
        cars["mid"] = {"Honda City", "Hyundai Creta", "Kia Seltos"};
        cars["high"] = {"BMW 3 Series", "Audi A4", "Mercedes C-Class"};

        // Car features
        features["Tata Tiago"] = "Mileage: 20 km/l | Manual | Petrol | Price: ₹5 lakh";
        features["Maruti Alto"] = "Mileage: 22 km/l | Manual | Petrol | Price: ₹4 lakh";
        features["Hyundai i10"] = "Mileage: 19 km/l | Manual | Petrol | Compact hatchback | Price: ₹6 lakh";
        features["Honda City"] = "Mileage: 18 km/l | Automatic | Hybrid | Sedan | Price: ₹13 lakh";
        features["Hyundai Creta"] = "Mileage: 17 km/l | Manual | Diesel | SUV | Price: ₹15 lakh";
        features["Kia Seltos"] = "Mileage: 16 km/l | Automatic | Petrol/Diesel | SUV | Price: ₹17 lakh";
        features["BMW 3 Series"] = "Mileage: 15 km/l | Automatic | Luxury Sedan | Price: ₹45 lakh";
        features["Audi A4"] = "Mileage: 17 km/l | Automatic | Petrol | Premium Sedan | Price: ₹47 lakh";
        features["Mercedes C-Class"] = "Mileage: 16 km/l | Automatic | Luxury Sedan | Price: ₹55 lakh";

        dealers = {"Tata", "Maruti", "Honda", "Hyundai", "BMW"};

        selected_car = "";
    }

    void greet() {
        cout << "🚗 Hello! I am your Car Assistant Chatbot.\n";
        cout << "I can help you find cars by budget, show features, and book test drives.\n";
    }

    void suggest_cars(int budget) {
        if (budget < 6) {
            cout << "Cars under ₹6 lakh: ";
            for (auto &c : cars["low"]) cout << c << ", ";
            cout << "\n";
        } else if (budget < 20) {
            cout << "Cars under ₹20 lakh: ";
            for (auto &c : cars["mid"]) cout << c << ", ";
            cout << "\n";
        } else {
            cout << "Luxury cars: ";
            for (auto &c : cars["high"]) cout << c << ", ";
            cout << "\n";
        }
    }

    void show_features(string car_name) {
        if (features.find(car_name) != features.end()) {
            cout << "🔍 " << car_name << " features:\n" << features[car_name] << "\n";
            selected_car = car_name;
        } else {
            cout << "❌ Sorry, I don’t have details for that car.\n";
        }
    }

    void book_appointment(string brand) {
        if (find(dealers.begin(), dealers.end(), brand) != dealers.end()) {
            cout << "✅ Appointment booked with " << brand << " dealer. They’ll contact you soon!\n";
        } else {
            cout << "❌ Invalid brand name. Try again with available ones: ";
            for (auto &b : dealers) cout << b << " ";
            cout << "\n";
        }
    }

    void handle_input(string user_input) {
        transform(user_input.begin(), user_input.end(), user_input.begin(), ::tolower);

        if (user_input.find("budget") != string::npos) {
            int budget = 0;
            cout << "Enter your budget in lakhs: ";
            cin >> budget;
            suggest_cars(budget);
        }
        else if (user_input.find("feature") != string::npos) {
            cin.ignore();
            string car_name;
            cout << "Enter the car name you want details for: ";
            getline(cin, car_name);
            show_features(car_name);
        }
        else if (user_input.find("book") != string::npos || user_input.find("appointment") != string::npos) {
            string brand;
            if (selected_car != "") {
                brand = selected_car.substr(0, selected_car.find(' ')); // first word as brand
                book_appointment(brand);
            } else {
                cout << "Enter car brand for booking (e.g., Honda, BMW): ";
                cin >> brand;
                book_appointment(brand);
            }
        }
        else if (user_input.find("exit") != string::npos || user_input.find("quit") != string::npos) {
            cout << "👋 Thanks for using Car Assistant! Drive safe.\n";
            exit(0);
        }
        else {
            cout << "🤔 I can help if you tell me your budget, ask for car features, or say 'book appointment'.\n";
        }
    }

    void run() {
        greet();
        while (true) {
            cout << "\nYou: ";
            string input;
            cin.ignore();
            getline(cin, input);
            handle_input(input);
        }
    }
};

// --------- MAIN FUNCTION ----------
int main() {
    CarChatbot bot;
    bot.run();
    return 0;
}
