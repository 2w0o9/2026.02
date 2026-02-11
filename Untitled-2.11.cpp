#include<iostream>

class IMotor{
	public:
		virtual void setoutput (double output) = 0;
		virtual double getspeed () const = 0;
		virtual void update () = 0;
		virtual ~IMotor () = default;	
};
class DJIMotor : public IMotor{	
	public:
	    void setoutput (double output) override{
			printf("[CAN BUS]ID: 0x201, Send Current: 500");
		}
        double getspeed() const override {
			return 1000.0;
		}
		void update () override {}
};
class SimMotor : public IMotor{
	private:
		double velocity_ = 0.0;
		double dt = 0.001;
		double M = 100;
		const double resistance_ = 0.1;
		double input_ = 0;
	
	public:
		void setoutput (double output) override{
			input_ = output;
		}
		
		double getspeed() const override {
			return velocity_;
		}
		
		void update () override {
			double force = input_ - resistance_*velocity_;
			double accel = force/M;
			velocity_ += accel * dt;
			if(velocity_ < 0) velocity_ = 0;			
		};
	};
	void testmotor(IMotor* motor){
		motor->setoutput(500.0);
    	for (int i = 0; i < 5; ++i) {
        motor->update();
        printf("speed after update %d: %.2f rpm\n", i+1, motor->getspeed());
}

}
int main(){
	DJIMotor a;
	testmotor(&a);
	SimMotor b;
	testmotor(&b);
	return 0;

}


