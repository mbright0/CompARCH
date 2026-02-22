// Malcolm Bright
#include <iostream> 
#include <string>
#include <cstdint>
#include <bitset>
#include <limits>
#include <sstream>

class Processor32{
   private:
      int overflow_flag {};
      int saturated_flag {};
      std::string output;
     
      const int32_t max_int= std::numeric_limits<int>::max();
      const int32_t min_int = std::numeric_limits<int>::min();

      int32_t intValue {};

   public:
      std::bitset<32> value;
      std::string format;

      Processor32(int x, std::string y){
	 value = x;
	 format = y;
      };
      
      int binToDecimal(std::bitset<32> bin){
	 uint32_t decimal = static_cast<uint32_t>(bin.to_ulong()); 
	 return decimal;
      };

      std::string binToHEX(std::bitset<32> bin){
	 uint32_t decimal = binToDecimal(bin);
	 
	 std::stringstream hexadecimal;
	 hexadecimal << std::uppercase << std::hex << decimal;
	 return hexadecimal.str();
      };

      void overflowDetection(std::bitset<32> bin){
	 intValue = static_cast<uint32_t>(bin.to_ulong()); 
	 if(max_int < intValue){
	    overflow_flag = 1;
	    saturated_flag = 1;
	    value = max_int;

	 }if(min_int > intValue){
	    overflow_flag = 1;
	    saturated_flag = 1;
	    value = min_int; 

	 }else{
	    overflow_flag = 0;
	    saturated_flag = 0;
	 };
      };

      void formatting() {
	 if(format =="BIN"){
	    output= "BINARY: " + value.to_string();
	 }if(format == "DEC"){

	    output= "DECIMAL: " + std::to_string(binToDecimal(value));
	 }if(format == "HEX"){
	    
	    output = "HEXADECIMAL: " + binToHEX(value);
	 };
      };


      void produceOutput(){
	 overflowDetection(value);
	 formatting();
	 std::cout << "Original Input: " << value <<"\n"; 
	 std::cout << output << "\n";
	 std::cout << "Overflow flag: " << overflow_flag << " Saturated flag: " << saturated_flag << "\n";

      };
      
};


int main() {
   int x{};
   std::string y{}; 
   
   std::cout << "Enter Value(postive integer):\n";
   std::cin >> x;
   
   std::cout << "Output Format {DEC, BIN, HEX}\n";
   std::cin >> y;
  
   Processor32 demo(x,y);
   demo.produceOutput();
   return 0;
}
