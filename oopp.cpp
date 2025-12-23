// Include necessary libraries
#include <iostream>       // For input/output operations
#include <fstream>        // For file operations (reading/writing files)
#include <string>         // For string data type
#include <vector>         // For dynamic arrays (vector)
#include <ctime>          // For time/date functions
#include <limits>         // For numeric limits (INT_MIN, INT_MAX)
#include <sstream>        // For string stream operations
#include <cctype>         // For character type functions (isalpha, isdigit)
using namespace std;      // Use standard namespace to avoid std:: prefix

// Function to validate integer input from user
int get_valid_int(const string& prompt = "", int minVal = INT_MIN, int maxVal = INT_MAX) {
    int value;  // Variable to store the integer value
    
    // Keep asking until valid input is received
    while (true) {
        // Show prompt message if provided
        if (!prompt.empty()) {
            cout << prompt;
        }
        
        string input;  // Store user input as string
        getline(cin, input);  // Read entire line of input
        
        stringstream ss(input);  // Convert string to stream for extraction
        
        // Check if input can be converted to integer and nothing else remains
        if (ss >> value && ss.eof()) {
            // Check if value is within allowed range
            if (value >= minVal && value <= maxVal) {
                return value;  // Return valid integer
            } else {
                // Show range error message
                cout << "Please enter a number between " << minVal << " and " << maxVal << ": ";
            }
        } else {
            // Show general error message for invalid input
            cout << "Invalid input! Please enter a valid number: ";
        }
    }
}

// Function to check if device name is valid (only letters, spaces and apostrophes)
bool is_valid_device_name(const string& name) {
    // Check if name is empty
    if (name.empty()) {
        return false;  // Empty name is invalid
    }
    
    // Check each character in the name
    for (char c : name) {
        // Allow only alphabets, spaces and apostrophes
        if (!isalpha(c) && c != ' ' && c != '\'') {
            return false;  // Invalid character found
        }
    }
    
    // Check if name has at least one alphabet character
    bool has_alpha = false;
    for (char c : name) {
        if (isalpha(c)) {
            has_alpha = true;  // Found at least one letter
            break;
        }
    }
    
    return has_alpha;  // Return true if name has at least one letter
}

// Function to get and validate device name from user
string get_valid_device_name(const string& prompt) {
    string name;  // Variable to store device name
    
    // Keep asking until valid device name is provided
    while (true) {
        cout << prompt;  // Show prompt message
        getline(cin, name);  // Read device name from user
        
        // Check for empty name
        if (name.empty()) {
            cout << "Device name cannot be empty! Please enter a name: ";
        } 
        // Check if name contains invalid characters
        else if (!is_valid_device_name(name)) {
            cout << "Invalid device name! Please use only letters and spaces (e.g., 'Living Room Light'): ";
        } 
        else {
            // Trim leading and trailing spaces from the name
            size_t start = name.find_first_not_of(" ");  // Find first non-space
            size_t end = name.find_last_not_of(" ");     // Find last non-space
            
            // If valid positions found, extract the trimmed name
            if (start != string::npos && end != string::npos) {
                name = name.substr(start, end - start + 1);
                
                // Capitalize first letter of each word in the name
                bool new_word = true;  // Flag to track start of new word
                for (size_t i = 0; i < name.length(); i++) {
                    if (new_word && isalpha(name[i])) {
                        name[i] = toupper(name[i]);  // Capitalize first letter of word
                        new_word = false;  // Not a new word anymore
                    } else if (name[i] == ' ') {
                        new_word = true;  // Next character starts a new word
                    } else {
                        name[i] = tolower(name[i]);  // Make other letters lowercase
                    }
                }
            }
            break;  // Exit loop with valid name
        }
    }
    return name;  // Return the validated and formatted name
}

// Custom exception class for smart home system errors
class smart_home_exception : public exception {
private:
    string message;  // Store error message
    
public:
    // Constructor to set error message
    smart_home_exception(string msg) : message(msg) {}
    
    // Override what() function to return error message
    const char* what() const noexcept override {
        return message.c_str();  // Convert string to C-style string
    }
};

// Abstract base class for all devices (Abstraction)
class Device {
protected:
    string name;        // Device name
    bool is_on;         // Device status (on/off)
    time_t last_update; // Last update timestamp
    
    // Private helper function to get current time as string
    string get_current_time() {
        time_t now = time(0);          // Get current time
        char* dt = ctime(&now);        // Convert to readable string
        string time_str(dt);           // Convert to C++ string
        time_str.erase(time_str.length() - 1); // Remove newline character
        return time_str;               // Return time string
    }
    
public:
    // Constructor to initialize device
    Device(string n) {
        name = n;                // Set device name
        is_on = false;           // Default status is off
        last_update = time(0);   // Set initial update time
    }
    
    // Virtual destructor for proper cleanup
    virtual ~Device() {}
    
    // Pure virtual functions (must be implemented by derived classes)
    virtual void turn_on() = 0;      // Turn device on
    virtual void turn_off() = 0;     // Turn device off
    virtual void show_status() = 0;  // Show device status
    virtual void settings() = 0;     // Adjust device settings
    
    // Getter functions
    string get_name() const {
        return name;  // Return device name
    }
    
    bool get_status() const {
        return is_on;  // Return device status
    }
    
    time_t get_last_update() const {
        return last_update;  // Return last update time
    }
    
    // Update the last update time to current time
    void update_time() {
        last_update = time(0);
    }
    
    // Save action to log file
    void save_log(string action) {
        try {
            // Open log file in append mode
            ofstream file("home_log.txt", ios::app);
            
            // Check if file opened successfully
            if (!file.is_open()) {
                throw smart_home_exception("Could not open log file for writing");
            }
            
            // Write log entry with timestamp, device name and action
            file << "[" << get_current_time() << "] " << name << " " << action << endl;
            file.close();  // Close file
        } catch (const exception& e) {
            // Show warning if logging fails
            cout << "Warning: " << e.what() << endl;
        }
    }
    
    // Perform action and update log
    void perform_action(string action) {
        cout << "\n=== Performing Action ===\n";
        update_time();      // Update timestamp
        save_log(action);   // Save action to log
    }
};

// Derived class for Light devices
class Light : public Device {
private:
    int brightness;  // Brightness level (0-100%)
    
public:
    // Constructor to initialize light
    Light(string n) : Device(n) {
        brightness = 50;  // Default brightness 50%
    }
    
    // Turn light on
    void turn_on() override {
        is_on = true;  // Set status to on
        cout << " " << name << " is now ON\n";
        perform_action("turned ON");  // Log the action
    }
    
    // Turn light off
    void turn_off() override {
        is_on = false;  // Set status to off
        cout << " " << name << " is now OFF\n";
        perform_action("turned OFF");  // Log the action
    }
    
    // Show light status
    void show_status() override {
        cout << " Light: " << name << endl;
        cout << " Status: " << (is_on ? "ON" : "OFF") << endl;  // Ternary operator for status
        cout << " Brightness: " << brightness << "%" << endl;
        
        // Convert time to readable format
        char* time_str = ctime(&last_update);
        cout << "   Last Update: " << time_str;
    }
    
    // Adjust light settings (brightness)
    void settings() override {
        cout << "\n=== Light Settings ===\n";
        cout << "Current brightness: " << brightness << "%\n";
        
        // Get new brightness from user (0-100)
        brightness = get_valid_int("Enter brightness (0-100): ", 0, 100);
        cout << "Brightness set to " << brightness << "%\n";
        
        // Log brightness change
        perform_action("brightness changed to " + to_string(brightness) + "%");
    }
    
    // Getter for brightness
    int get_brightness() const {
        return brightness;
    }
};

// Derived class for AC devices
class AC : public Device {
private:
    int temperature;  // Temperature setting
    
public:
    // Constructor to initialize AC
    AC(string n) : Device(n) {
        temperature = 24;  // Default temperature 24°C
    }
    
    // Turn AC on
    void turn_on() override {
        is_on = true;  // Set status to on
        cout << " " << name << " is now ON\n";
        perform_action("turned ON");  // Log the action
    }
    
    // Turn AC off
    void turn_off() override {
        is_on = false;  // Set status to off
        cout << " " << name << " is now OFF\n";
        perform_action("turned OFF");  // Log the action
    }
    
    // Show AC status
    void show_status() override {
        cout << " AC: " << name << endl;
        cout << "   Status: " << (is_on ? "ON" : "OFF") << endl;
        cout << "   Temperature: " << temperature << "C" << endl;
        
        // Convert time to readable format
        char* time_str = ctime(&last_update);
        cout << "   Last Update: " << time_str;
    }
    
    // Adjust AC settings (temperature)
    void settings() override {
        cout << "\n=== AC Settings ===\n";
        cout << "Current temperature: " << temperature << "C\n";
        
        // Get new temperature from user (16-30°C)
        temperature = get_valid_int("Enter temperature (16-30): ", 16, 30);
        cout << "Temperature set to " << temperature << "C\n";
        
        // Log temperature change
        perform_action("temperature changed to " + to_string(temperature) + "C");
    }
};

// Derived class for Fan devices
class Fan : public Device {
private:
    int speed;  // Fan speed (0-5)
    
public:
    // Constructor to initialize fan
    Fan(string n) : Device(n) {
        speed = 3;  // Default speed 3/5
    }
    
    // Turn fan on
    void turn_on() override {
        is_on = true;  // Set status to on
        cout << " " << name << " is now ON\n";
        perform_action("turned ON");  // Log the action
    }
    
    // Turn fan off
    void turn_off() override {
        is_on = false;  // Set status to off
        cout << " " << name << " is now OFF\n";
        perform_action("turned OFF");  // Log the action
    }
    
    // Show fan status
    void show_status() override {
        cout << " Fan: " << name << endl;
        cout << "   Status: " << (is_on ? "ON" : "OFF") << endl;
        cout << "   Speed: " << speed << "/5" << endl;
        
        // Convert time to readable format
        char* time_str = ctime(&last_update);
        cout << "   Last Update: " << time_str;
    }
    
    // Adjust fan settings (speed)
    void settings() override {
        cout << "\n=== Fan Settings ===\n";
        cout << "Current speed: " << speed << "/5\n";
        
        // Get new speed from user (0-5)
        speed = get_valid_int("Enter speed (0-5): ", 0, 5);
        cout << "Speed set to " << speed << "/5\n";
        
        // Log speed change
        perform_action("speed changed to " + to_string(speed));
    }
};

// Derived class for Door Lock devices
class Door_Lock : public Device {
public:
    // Constructor to initialize door lock
    Door_Lock(string n) : Device(n) {}
    
    // Lock the door
    void turn_on() override {
        is_on = true;  // Set status to locked
        cout << " " << name << " is now LOCKED\n";
        perform_action("LOCKED");  // Log the action
    }
    
    // Unlock the door
    void turn_off() override {
        is_on = false;  // Set status to unlocked
        cout << " " << name << " is now UNLOCKED\n";
        perform_action("UNLOCKED");  // Log the action
    }
    
    // Show door lock status
    void show_status() override {
        cout << " Door: " << name << endl;
        cout << "   Status: " << (is_on ? "LOCKED" : "UNLOCKED") << endl;
        
        // Convert time to readable format
        char* time_str = ctime(&last_update);
        cout << "   Last Update: " << time_str;
    }
    
    // Door lock settings (no additional settings)
    void settings() override {
        cout << "\n=== Door Lock Settings ===\n";
        cout << "No additional settings available for door lock.\n";
    }
};

// User management system for authentication
class user_system {
private:
    vector<pair<string, string>> users;  // Store username-password pairs
    
    // Load users from file
    void load_users() {
        try {
            ifstream file("users.txt");  // Open users file
            
            if (file.is_open()) {
                string line;
                // Read each line from file
                while (getline(file, line)) {
                    // Find last space separating username and password
                    size_t last_space_pos = line.find_last_of(' ');
                    
                    // If valid format found, extract username and password
                    if (last_space_pos != string::npos && last_space_pos > 0) {
                        string user_name = line.substr(0, last_space_pos);
                        string password = line.substr(last_space_pos + 1);
                        users.push_back({user_name, password});  // Add to users list
                    }
                }
                file.close();  // Close file
            }
        } catch (const exception& e) {
            // Show warning if loading fails
            cout << "Warning: Could not load user data - " << e.what() << endl;
        }
    }
    
    // Save users to file
    void save_users() {
        try {
            ofstream file("users.txt");  // Open users file for writing
            
            if (!file.is_open()) {
                throw smart_home_exception("Could not save user data");
            }
            
            // Write each user's data to file
            for (const auto& user : users) {
                file << user.first << " " << user.second << endl;
            }
            file.close();  // Close file
        } catch (const exception& e) {
            // Show error if saving fails
            cout << "Error: " << e.what() << endl;
        }
    }
    
public:
    // Constructor to load users when system starts
    user_system() {
        load_users();
    }
    
    // User login function
    bool login(string& user_name) {
        string password;
        cout << "\n=== LOGIN ===\n";
        
        // Get username and password from user
        cout << "Username: ";
        getline(cin, user_name);
        cout << "Password: ";
        getline(cin, password);
        
        // Check if credentials match any stored user
        for (const auto& user : users) {
            if (user.first == user_name && user.second == password) {
                cout << "\nLogin successful! Welcome, " << user_name << "!\n\n";
                return true;  // Login successful
            }
        }
        
        // If no match found
        cout << "\nLogin failed! Invalid username or password.\n";
        return false;  // Login failed
    }
    
    // User sign up function
    bool sign_up() {
        string user_name, password, email, phone;
        cout << "\n=== SIGN UP ===\n";
        
        // Get username with validation
        while (true) {
            cout << "Choose username: ";
            getline(cin, user_name);
            
            bool valid = true;
            // Check each character in username
            for (char c : user_name) {
                // Allow letters, numbers and spaces only
                if (!isalnum(c) && c != ' ') {
                    valid = false;
                    break;
                }
            }
            
            // Validate username
            if (user_name.empty()) {
                cout << "Username cannot be empty!\n";
            } else if (!valid) {
                cout << "Username can only contain letters, numbers, and spaces!\n";
            } else {
                // Check if username already exists
                bool exists = false;
                for (const auto& user : users) {
                    if (user.first == user_name) {
                        exists = true;
                        break;
                    }
                }
                
                if (exists) {
                    cout << "Username already exists! Please choose another.\n";
                } else {
                    break;  // Username is valid and available
                }
            }
        }
        
        // Get email with validation
        while (true) {
            cout << "Enter email (letters only, e.g., user@example.com): ";
            getline(cin, email);
            
            // Check email format
            size_t at_pos = email.find('@');      // Find @ symbol
            size_t dot_pos = email.find('.', at_pos);  // Find . after @
            
            // Validate email format
            if (at_pos == string::npos || dot_pos == string::npos || dot_pos <= at_pos + 1) {
                cout << "Invalid email format! Please include '@' and '.'\n";
                continue;
            }
            
            // Check email characters
            bool valid = true;
            for (char c : email) {
                // Allow only valid email characters
                if (!isalpha(c) && !isdigit(c) && c != '@' && c != '.' && c != '_' && c != '-') {
                    valid = false;
                    break;
                }
            }
            
            if (valid) {
                break;  // Email is valid
            } else {
                cout << "Email can only contain letters, numbers, @, ., _, and -\n";
            }
        }
        
        // Get phone number with validation
        while (true) {
            cout << "Enter phone number (digits only, e.g., 1234567890): ";
            getline(cin, phone);
            
            // Check if phone contains only digits
            bool valid = true;
            for (char c : phone) {
                if (!isdigit(c)) {
                    valid = false;
                    break;
                }
            }
            
            // Validate phone number length
            if (valid && phone.length() >= 10) {
                break;  // Phone is valid
            } else {
                cout << "Phone number must contain only digits and be at least 10 digits long!\n";
            }
        }
        
        // Get password
        cout << "Choose password: ";
        getline(cin, password);
        
        // Add new user to system
        users.push_back({user_name, password});
        save_users();  // Save updated user list
        
        // Show confirmation message
        cout << "\nAccount created successfully!\n";
        cout << "Username: " << user_name << endl;
        cout << "Email: " << email << endl;
        cout << "Phone: " << phone << endl;
        cout << "You can now login with your credentials.\n\n";
        
        return true;  // Sign up successful
    }
    
    // Check if any users exist in the system
    bool user_exists() const {
        return !users.empty();  // Return true if users vector is not empty
    }
};

// Main controller class for the smart home system
class Home_controller {
private:
    vector<Device*> devices;   // List of all devices in home
    user_system user_system_;  // User authentication system
    
public:
    // Constructor to initialize default devices
    Home_controller() {
        // Create default devices
        devices.push_back(new Light("Living Room Light"));
        devices.push_back(new AC("Bedroom AC"));
        devices.push_back(new Fan("Kitchen Fan"));
        devices.push_back(new Door_Lock("Main Door"));
        devices.push_back(new Light("Bedroom Light"));
    }
    
    // Destructor to clean up dynamically allocated devices
    ~Home_controller() {
        // Delete all device objects to prevent memory leaks
        for (auto device : devices) {
            delete device;
        }
    }
    
    // Display main menu options
    void show_menu() {
        cout << "\n================================\n";
        cout << "    SMART HOME CONTROLLER\n";
        cout << "================================\n";
        cout << "1. Control a device\n";
        cout << "2. Show all device status\n";
        cout << "3. View device logs\n";
        cout << "4. Add new device\n";
        cout << "5. Logout\n";
        cout << "6. Exit System\n";
        cout << "================================\n";
    }
    
    // List all available devices
    void list_devices() const {
        cout << "\n--- YOUR DEVICES ---\n";
        // Display each device with number
        for (size_t i = 0; i < devices.size(); i++) {
            cout << i + 1 << ". " << devices[i]->get_name() << endl;
        }
        cout << endl;
    }
    
    // Control a specific device
    void control_device() {
        try {
            list_devices();  // Show device list
            
            // Let user select a device
            cout << "Select device number (0 to cancel): ";
            int device_num = get_valid_int("", 0, devices.size());
            
            if (device_num == 0) return;  // User cancelled
            
            // Get selected device
            Device* selected = devices[device_num - 1];
            
            // Show device control options
            cout << "\n=== Device Control ===\n";
            cout << "1. Turn ON\n";
            cout << "2. Turn OFF\n";
            cout << "3. Adjust Settings\n";
            cout << "4. Check Status\n";
            cout << "5. Back to Main Menu\n";
            cout << "Enter choice: ";
            
            // Get user's choice
            int choice = get_valid_int("", 1, 5);
            
            // Execute selected action
            switch (choice) {
                case 1:
                    selected->turn_on();   // Turn device on
                    break;
                case 2:
                    selected->turn_off();  // Turn device off
                    break;
                case 3:
                    selected->settings();  // Adjust device settings
                    break;
                case 4:
                    selected->show_status();  // Show device status
                    break;
                case 5:
                    return;  // Return to main menu
            }
        } catch (const smart_home_exception& e) {
            // Handle smart home specific errors
            cout << "Error: " << e.what() << endl;
        } catch (const exception& e) {
            // Handle general errors
            cout << "Unexpected error: " << e.what() << endl;
        }
    }
    
    // Show status of all devices
    void show_all_status() {
        cout << "\n=== CURRENT STATUS (with Date/Time) ===\n";
        cout << "Total devices: " << devices.size() << endl;
        cout << "----------------------------------------\n";
        
        // Display status for each device
        for (size_t i = 0; i < devices.size(); i++) {
            cout << "\nDevice " << i + 1 << ":\n";
            devices[i]->show_status();  // Show device status
            cout << endl;
        }
    }
    
    // View device logs from log file
    void view_logs() {
        try {
            ifstream file("home_log.txt");  // Open log file
            
            cout << "\n=== DEVICE LOGS ===\n";
            if (file.is_open()) {
                string line;
                int count = 0;
                
                // Read and display each log entry
                while (getline(file, line)) {
                    cout << line << endl;
                    count++;  // Count log entries
                }
                file.close();  // Close file
                
                // Show summary
                if (count == 0) {
                    cout << "No logs found.\n";
                } else {
                    cout << "\nTotal log entries: " << count << endl;
                }
            } else {
                cout << "No logs found or log file doesn't exist.\n";
            }
            cout << endl;
        } catch (const exception& e) {
            // Handle file reading errors
            cout << "Error reading logs: " << e.what() << endl;
        }
    }
    
    // Add a new device to the system
    void add_new_device() {
        cout << "\n=== ADD NEW DEVICE ===\n";
        cout << "Select device type:\n";
        cout << "1. Light\n";
        cout << "2. AC\n";
        cout << "3. Fan\n";
        cout << "4. Door Lock\n";
        cout << "5. Cancel\n";
        cout << "Enter choice: ";
        
        // Get device type choice
        int choice = get_valid_int("", 1, 5);
        if (choice == 5) return;  // User cancelled
        
        // Get valid device name from user
        string name = get_valid_device_name("Enter device name (letters and spaces only): ");
        
        try {
            Device* new_device = nullptr;  // Pointer for new device
            
            // Create device based on selected type
            switch (choice) {
                case 1:
                    new_device = new Light(name);  // Create Light
                    break;
                case 2:
                    new_device = new AC(name);     // Create AC
                    break;
                case 3:
                    new_device = new Fan(name);    // Create Fan
                    break;
                case 4:
                    new_device = new Door_Lock(name);  // Create Door Lock
                    break;
                default:
                    throw smart_home_exception("Invalid device type!");
            }
            
            // Add new device to devices list
            devices.push_back(new_device);
            cout << "\nDevice '" << name << "' added successfully!\n";
            
            // Log device addition
            new_device->save_log("device added to system");
            
        } catch (const smart_home_exception& e) {
            // Handle device creation errors
            cout << "Error: " << e.what() << endl;
        }
    }
    
    // Main run function - entry point of the system
    void run() {
        // Display welcome banner
        cout << "\n";
        cout << "=========================================\n";
        cout << "*--------WELCOME TO SMART HOME--------*\n";
        cout << "*---------Automation System---------*\n";
        cout << "=========================================\n";
        cout << "\n\n";
        
        string user_name;  // Store logged in username
        
        // Check if any users exist
        if (user_system_.user_exists()) {
            cout << "Existing users found. You can login.\n";
        }
        
        // Main authentication loop
        while (true) {
            cout << "\n=== MAIN MENU ===\n";
            cout << "1. Sign Up\n";
            cout << "2. Login\n";
            cout << "3. Exit System\n";
            cout << "Choose: ";
            
            // Get user choice
            int option = get_valid_int("", 1, 3);
            
            // Process user choice
            if (option == 1) {
                // Sign up new user
                if (user_system_.sign_up()) {
                    cout << "Please login with your new credentials.\n";
                }
            } else if (option == 2) {
                // Login existing user
                if (user_system_.login(user_name)) {
                    main_control_loop();  // Enter main control system
                }
            } else if (option == 3) {
                // Exit system
                cout << "\nThank you for using Smart Home System!\n";
                cout << "Goodbye!\n";
                break;  // Exit authentication loop
            }
        }
    }
    
    // Main control loop after successful login
    void main_control_loop() {
        // Keep showing menu until user logs out
        while (true) {
            show_menu();  // Display control menu
            cout << "Enter your choice: ";
            
            // Get user's menu choice
            int choice = get_valid_int("", 1, 6);
            
            // Process menu choice
            switch (choice) {
                case 1:
                    control_device();  // Control a specific device
                    break;
                case 2:
                    show_all_status();  // Show all device status
                    break;
                case 3:
                    view_logs();  // View device logs
                    break;
                case 4:
                    add_new_device();  // Add new device
                    break;
                case 5:
                    cout << "\nLogging out...\n";
                    
                    // Save logout log entry
                    try {
                        ofstream logFile("home_log.txt", ios::app);
                        if (logFile.is_open()) {
                            time_t now = time(0);
                            char* dt = ctime(&now);
                            string timeStr(dt);
                            timeStr.erase(timeStr.length() - 1);
                            logFile << "[" << timeStr << "] SYSTEM User logged out\n";
                            logFile.close();
                        }
                    } catch (const exception& e) {
                        cout << "Warning: Could not save logout log - " << e.what() << endl;
                    }
                    return;  // Return to authentication menu
                    
                case 6:
                    {
                        // Ask for confirmation before exiting
                        cout << "\nAre you sure you want to exit? You will be logged out automatically. (y/n): ";
                        string confirm;
                        getline(cin, confirm);
                        
                        // Check confirmation
                        if (confirm == "y" || confirm == "Y" || confirm == "yes" || confirm == "YES") {
                            cout << "\nLogging out and exiting system...\n";
                            
                            // Save exit log entry
                            try {
                                ofstream logFile("home_log.txt", ios::app);
                                if (logFile.is_open()) {
                                    time_t now = time(0);
                                    char* dt = ctime(&now);
                                    string timeStr(dt);
                                    timeStr.erase(timeStr.length() - 1);
                                    logFile << "[" << timeStr << "] SYSTEM User exited the system\n";
                                    logFile.close();
                                }
                            } catch (const exception& e) {
                                cout << "Warning: Could not save exit log - " << e.what() << endl;
                            }
                            
                            // Exit message
                            cout << "\nThank you for using Smart Home System!\n";
                            cout << "Goodbye!\n";
                            exit(0);  // Terminate program
                        } else {
                            cout << "Exit cancelled. Returning to main menu.\n";
                        }
                        break;
                    }
            }
        }
    }
};

// Main function - program entry point
int main() {
    try {
        cout << "Starting Smart Home System...\n";
        
        // Create home controller object
        Home_controller my_home;
        
        // Run the system
        my_home.run();
        
        return 0;  // Program ended successfully
        
    } catch (const exception& e) {
        // Handle any uncaught exceptions
        cout << "Fatal error: " << e.what() << endl;
        return 1;  // Program ended with error
    }
    return 0;
}