#include <iostream>
#include <vector>
#include <string>
#include <memory>

using namespace std;

struct DataPoint {
	double value;
	string label;
	int timeStamp;
};

struct Config{
	string mode;
	double threshold;
	bool enabled;
};

struct SensorData{
	string sensorId;
	double reading;
	int batteryLevel;
};

class DataManager{
	private:
	vector<SensorData*> sensors;

	public:
	// Add sensor with safety checks
	bool addSensor(const string& id, double reading, int batteryLevel){
		if (id.empty() || batteryLevel < 0 || batteryLevel > 100){		// 1. Input validation before allocation
			cout << "Invalid sensor data provided" << endl;
			return false;
		}

		SensorData* newSensorData = new SensorData{id, reading, batteryLevel};
		sensors.push_back(newSensorData);
		cout << "Added sensor: " << id << endl;
		return true;
	}
	// Find sensor by ID using safe pointer handling
	SensorData* findSensorData(const string& id){		// 4. Safe search and update operations
		for (SensorData* sensor: sensors){
			if (sensor != nullptr && sensor -> sensorId == id){		// 2. Systematic null checking
				return sensor;
			}
		}
		return nullptr;		// Not found
	}
	// Update sensor reading w/ reference for efficiency
	bool updateSensorReading(const string& id, double newReading){
		SensorData* sensor = findSensorData(id);

		if (sensor != nullptr){		// 2. Systematic null checking
			sensor -> reading = newReading;
			cout << "\nUpdated " << sensor-> sensorId << " reading to " << sensor->reading << endl;
			return true;
		}
		cout << "Sensor " << id << " not found" << endl;
		return false;
	}
	
	void displayAllSensors() const{
		cout << "\n=== All Sensors ===" << endl;
		for (const SensorData* sensor : sensors){
			if (sensor != nullptr){		// 2. Systematic null checking
				cout << "ID: " << sensor -> sensorId << " | Reading: " << sensor -> reading << " | Battery: " << sensor -> batteryLevel << "%" << endl;
			}
		}
	}

	~DataManager(){		// 3. RAII through destructors
		cout << "/nCleaning up DataManager..." << endl;
		for(SensorData* sensor : sensors){
			if(sensor != nullptr){		// 2. Systematic null checking
				delete sensor;
			}
		}
		sensors.clear();
	}
};


// Function using reference for efficient parameter passing
void processDataPoint(DataPoint& data){
	data.value *= 1.1;													// Apply 10% scaling factor
	data.timeStamp += 10000;											// Update timestamp
	cout << "Processed: " << data.label << " = " << data.value << endl;
}

// Function using const reference for read-only access
void displayDataPoint(const DataPoint& data) {
	cout << "Data: " << data.label << " | Value: " << data.value << " | Time: " << data.timeStamp << endl;
}

// Function to create a new data point dynamically
DataPoint* createDataPoint(double val, const string& lab, int time){
	DataPoint* newData = new DataPoint;
	newData->value = val;
	newData->label = lab;
	newData->timeStamp = time;

	cout << "Created data point at address: " << newData << endl;
	return newData;
}
void deleteDataPoint(DataPoint*& dataPtr) {
	if (dataPtr != nullptr){
		cout << "Deleting data point: " << dataPtr -> label << endl;
		delete dataPtr;
		dataPtr = nullptr;		// Prevent dangling pointer
	}
}


// Function using reference - always valid, cannot be reassigned
void updateConfigByReference(Config& config, const string& new_mode){
	config.mode = new_mode;
	config.enabled = true;
	cout << "Updated config via reference: " << config.mode << endl;
}

// Function using pointer - can be null, can be reassigned
void updateConfigByPointer(Config* config, const string& new_mode){
	if (config != nullptr){
		config -> mode = new_mode;
		config -> enabled = true;
		cout << "Updated config via pointer: " << config -> mode << endl;
	}
	else {
		cout << "Cannot update: null pointer received" << endl;
	}
}

int main() {

	// TASK 1
	/*DataPoint sensor1(25.5, "Temperature", 1000);
	cout << "=== Before Processing ===" << endl;
	displayDataPoint(sensor1);

	// Create reference to the data point
	DataPoint& sensorRef = sensor1;
	cout << "\nReference value: " << sensorRef.value << endl;
	cout << "Original and reference have same address: "
		<< (&sensor1 == &sensorRef ? "true" : "false") << endl;
	processDataPoint(sensorRef);

	cout << "\n=== After Processing ===" << endl;
	displayDataPoint(sensor1);										// Shows modified values
	cout << endl;
	// How do references avoid copying the entire DataPoint structure? By refering to the original value
	// What happens when you modify data through the reference ? It modifies the original as the reference is an alias

	// Add another DataPoint and create a reference to it
	DataPoint sensor2(35.5, "Pressure", 1500);
	DataPoint& anotherSensorRef = sensor2;
	cout << "=== Before Processing ===" << endl;
	displayDataPoint(sensor2);
	cout << "\nReference value: " << anotherSensorRef.value << endl;
	cout << "Original and reference have same address: "
		<< (&sensor2 == &anotherSensorRef ? "true" : "false") << endl;
	processDataPoint(anotherSensorRef);

	cout << "\n=== After Processing ===" << endl;
	displayDataPoint(sensor2);

	// Try to reassign the reference to point to the new DataPoint (this will show you a key limitation)
	cout << "\nReassigning reference" << endl;
	//displayDataPoint(anotherSensorRef);
	anotherSensorRef = sensor1;			// This copies data, doesn't reassign reference
	cout << "\nReference value: " << &anotherSensorRef.value << " | " << &sensor1.value << " | " << &sensor2.value << endl;
	//displayDataPoint(anotherSensorRef);
	*/

	// TASK 2
	
	// Create data points using pointers
	DataPoint* humidity = createDataPoint(65.2, "Humidity", 2000);
	DataPoint* pressure = createDataPoint(1013.25, "Pressure", 2000);

	cout << endl;
	// Access data through pointers

	if (humidity != nullptr){
		cout << "Humidity: " << humidity -> value << endl;
		cout << "Address stored in humidity pointer: " << humidity << endl;
		cout << "Address of humidity pointer itself: " << &humidity << endl;
		
		// Modify value thru pointer
		humidity -> value += 5;
		cout << "Updated humidity: " << humidity -> value << "%" << endl;
	}

	cout << endl;

	if (pressure != nullptr){
		cout << "Pressure: " << pressure -> value << endl;
		cout << "Address stored in pressure pointer: " << pressure << endl;
		cout << "Address of pressure pointer itself: " << &pressure << endl;
		
		// Modify value thru pointer
		pressure -> value *= 1.05;
		cout << "Updated pressure: " << pressure -> value << "mmHg" << endl;
	}
	
	// Pointer arithmetic demonstration
	cout << "\n=== Pointer Arithmetic ===" << endl;
	DataPoint data[3] = {
		{10.5, "Sensor1", 1000},
		{20.3, "Sensor2", 1001},
		{30.8, "Sensor3", 1002}
	};

	DataPoint* arrayPtr = data;		// Points to first element

	for (int i = 0; i < 3; i++){
		cout << "Element " << i << ": " << arrayPtr->label << " = " << arrayPtr ->value << endl;
		arrayPtr++;		// Move to next element
	}

	cout << endl;

	// Clean up dynamically allocated memory
	deleteDataPoint(humidity);
	deleteDataPoint(pressure);

	// Verify pointers are now null
	cout << "Humidity pointer after deletion: " << humidity << endl;
	cout << "Pressure pointer after deletion: " << pressure << endl;

	// Why do we check for nullptr before dereferencing? To check if the pointer is null, which is undefined behavior
	// 													  and can crash the program. (Avoid accesssing restricted/invalid memory address)
	// 
	// What's the difference between the address stored in a pointer and the address of the pointer itself? 
	//		- The address stored in a pointer is the memory address of the original value.																					
	// 		- The address of the pointer is the memory address of the pointer itself.


	// TASK 3
	// Build a system that demonstrates the key differences between references and pointers, showing when to use each approach.

	Config systemConfig("default", 50.0, false);
	Config backupConfig("backup", 75.0, false);

	cout << "=== Reference Behavior ===" << endl;
	Config& refConfig = systemConfig;
	cout << "Initial reference points to: " << refConfig.mode << endl;
	updateConfigByReference(refConfig, "production");
	cout << endl;
	// References cannot be reassigned to different objects
	// refConfig = backupConfig;    // This modifies systemConfig, doesn't reassign reference

	refConfig = backupConfig;		// This copies backupConfig data into systemConfig
	cout << "After 'reassignment': systemConfig.mode = " << systemConfig.mode << endl;
	cout << "backupConfig.mode still = " << backupConfig.mode << endl;

	cout << "\n=== Pointer Behavior ===" << endl;

	Config* ptrConfig = &systemConfig;
	
	cout << "Initial pointer points to: " << ptrConfig->mode << endl;
	updateConfigByPointer(ptrConfig, "testing");
	
	// Pointers can be reassigned to different objects
	ptrConfig = &backupConfig;		// Now points to different object
	cout << "After reassignment, pointer points to: " << ptrConfig->mode << endl;
	updateConfigByPointer(ptrConfig, "staging");
	cout << "systemConfig.mode = " << systemConfig.mode << endl;
	cout << "backupConfig.mode = " << backupConfig.mode << endl;
	
	// Demonstrate null pointer handling
	cout << "\n=== Null Pointer Safety ===" << endl;
	Config* nullPtr = nullptr;
	updateConfigByPointer(nullPtr, "invalid");		// Safe handling of null

	// TASK 4
	DataManager manager;

	// Add sensors to the system
	manager.addSensor("TEMP001", 23.5, 85);
	manager.addSensor("HUM001", 60.2, 92);
	manager.addSensor("", 15.0, 50);
	manager.addSensor("PRESS001", 1013.25, 105);
	manager.addSensor("PRESS001", 1013.25, 100);

	manager.displayAllSensors();

	// Update sensor readings
	manager.updateSensorReading("TEMP001", 24.8);
	manager.updateSensorReading("NONEXISTENT", 0.0);
	manager.displayAllSensors();

	// 
	SensorData* tempSensor = manager.findSensorData("TEMP001");
	if (tempSensor != nullptr){
		cout << "\nFound temperature sensor: " << tempSensor -> reading << "°C" << endl;
	} else {
		cout << "Temperature sensor not found" << endl;
	}
	
	return 0;
}