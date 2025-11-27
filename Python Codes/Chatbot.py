
# Car Recommendation and Booking Chatbot

class CarChatbot:
    def __init__(self):
        self.cars = {
            "low": ["Tata Tiago", "Maruti Alto", "Hyundai i10"],
            "mid": ["Honda City", "Hyundai Creta", "Kia Seltos"],
            "high": ["BMW 3 Series", "Audi A4", "Mercedes C-Class"]
        }

        self.features = {
            "Tata Tiago": "Mileage: 20 km/l | Manual | Petrol | Price: ₹5 lakh",
            "Maruti Alto": "Mileage: 22 km/l | Manual | Petrol | Price: ₹4 lakh",
            "Hyundai i10": "Mileage: 19 km/l | Manual | Petrol | Compact hatchback | Price: ₹6 lakh",
            "Honda City": "Mileage: 18 km/l | Automatic | Hybrid | Sedan | Price: ₹13 lakh",
            "Hyundai Creta": "Mileage: 17 km/l | Manual | Diesel | SUV | Price: ₹15 lakh",
            "Kia Seltos": "Mileage: 16 km/l | Automatic | Petrol/Diesel | SUV | Price: ₹17 lakh",
            "BMW 3 Series": "Mileage: 15 km/l | Automatic | Luxury Sedan | Price: ₹45 lakh",
            "Audi A4": "Mileage: 17 km/l | Automatic | Petrol | Premium Sedan | Price: ₹47 lakh",
            "Mercedes C-Class": "Mileage: 16 km/l | Automatic | Luxury Sedan | Price: ₹55 lakh"
        }
        self.dealers = ["Tata Motors", "Maruti", "Honda", "Hyundai", "BMW"]

        self.selected_car = None  # to remember user's choice

    def greet(self):
        print("🚗 Hello! I am your Car Assistant Chatbot.")
        print("I can help you find cars by your budget, show features, and book test drives.\n")

    def suggest_cars(self, budget):
        if budget < 6:
            print("Cars under ₹6 lakh:", ", ".join(self.cars["low"]))
        elif budget < 20:
            print("Cars under ₹20 lakh:", ", ".join(self.cars["mid"]))
        else:
            print("Luxury cars:", ", ".join(self.cars["high"]))

    def show_features(self, car_name):
        if car_name in self.features:
            print(f"🔍 {car_name} features:\n{self.features[car_name]}")
            self.selected_car = car_name
        else:
            print("❌ Sorry, I don’t have details for that car.")

    def book_appointment(self, brand):
        if brand in self.dealers:
            print(f"✅ Appointment booked with {brand} dealer. They’ll contact you soon!")
        else:
            print("❌ Invalid brand name. Try again with available ones:", ", ".join(self.dealers))

    def handle_input(self, user_input):
        user_input = user_input.lower()

        if "budget" in user_input:
            try:
                # extract number from user input (e.g. "my budget is 10 lakh")
                words = user_input.split()
                for w in words:
                    if w.isdigit():
                        budget = int(w)
                        self.suggest_cars(budget)
                        return True
                print("Please enter your budget in numbers, like 'My budget is 10 lakh'.")
            except:
                print("Couldn't understand your budget.")
            return True
        
        elif "feature" in user_input:
            car_name = input("Enter the car name you want details for: ")
            self.show_features(car_name)
            return True

        elif "book" in user_input or "appointment" in user_input:
            if self.selected_car:
                brand = self.selected_car.split()[0]  # assume brand is first word
                self.book_appointment(brand)
            else:
                brand = input("Enter car brand for booking (e.g., Honda, BMW): ")
                self.book_appointment(brand)
            return True

        elif "exit" in user_input or "quit" in user_input:
            print("👋 Thanks for using Car Assistant! Drive safe.")
            return False

        else:
            print("🤔 I can help if you tell me your budget, ask for car features, or say 'book appointment'.")
        return True

    def run(self):
        self.greet()
        while True:
            user_input = input("\nYou: ")
            if not self.handle_input(user_input):
                break


# Run the chatbot
if __name__ == "__main__":
    bot = CarChatbot()
    bot.run()
