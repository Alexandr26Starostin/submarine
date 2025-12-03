const unsigned int PIN_BUTTON_FORWARD  = 19;   //D19    //жёлтая  кнопка
const unsigned int PIN_BUTTON_SIDEWAYS = 21;   //D21    //синяя   кнопка
const unsigned int PIN_BUTTON_DEPTH    = 22;   //D22    //зелёная кнопка

const unsigned int PIN_CONTROL_FORWARD  = 14;  //D14    //на потенциометры
const unsigned int PIN_CONTROL_SIDEWAYS = 12;  //D12
const unsigned int PIN_CONTROL_DEPTH    = 13;  //D13

const unsigned long TIME_DELAY            = 400;
const unsigned long TIME_DELAY_SROP_MOTOR = 700;
      unsigned long last_time             = 0;

const int MIN_ANALOG       = 0;
const int MAX_ANALOG       = 4095;
const int MIN_PWM          = 0;
const int MAX_PWM          = 255;
const int MAX_PWM_NEGATIVE = -255;

const unsigned int PIN_MOTOR_FORWARD_0 = 18;  //D18   //оранжевый
const unsigned int PIN_MOTOR_FORWARD_1 = 5;   //D5

const unsigned int PIN_MOTOR_SIDEWAYS_0 = 17;   //D17    //синий
const unsigned int PIN_MOTOR_SIDEWAYS_1 = 16;   //D16

const unsigned int PIN_MOTOR1_DEPTH_0 = 32;   //D32   //зелёный
const unsigned int PIN_MOTOR1_DEPTH_1 = 33;   //D33 

const unsigned int PIN_MOTOR2_DEPTH_0 = 25;   //D25   //коричневый
const unsigned int PIN_MOTOR2_DEPTH_1 = 26;   //D26

const unsigned int PIN_DEBUG = 2;   //D2

//--------------------------------------------------------------

enum status_of_button_t
{
  NOT_PRESSED = 0,   //разжата
  PRESSED     = 1    //нажата
};

enum mode_of_work_motors_t
{
  NOT_WORK = 0,   //мотор не должен работать
  WORK     = 1    //мотор должен    работать
};

enum direction_spin_t
{
  FORWARD = 1,
  BACK    = 0
};

struct button_t 
{
  unsigned int               pin_of_button;
  //status_of_button_t  now_status_of_button;
  status_of_button_t last_status_of_button;
};

struct motor_t
{
  unsigned int pin_control_speed;
  
  //unsigned int channel_0;
  //unsigned int channel_1;

  unsigned int channel_passive;
  unsigned int channel_active;
  
  mode_of_work_motors_t mode_of_work;
  direction_spin_t      direction;
};

//--------------------------------------------------------------

button_t button_forward  = {PIN_BUTTON_FORWARD,  NOT_PRESSED};
button_t button_sideways = {PIN_BUTTON_SIDEWAYS, NOT_PRESSED};
button_t button_depth    = {PIN_BUTTON_DEPTH,    NOT_PRESSED};

motor_t motor_forward  = {PIN_CONTROL_FORWARD,  PIN_MOTOR_FORWARD_0,  PIN_MOTOR_FORWARD_1,  NOT_WORK, FORWARD};
                                                         
motor_t motor_sideways = {PIN_CONTROL_SIDEWAYS, PIN_MOTOR_SIDEWAYS_0, PIN_MOTOR_SIDEWAYS_1, NOT_WORK, FORWARD};
                                                         
motor_t motor_depth_0  = {PIN_CONTROL_DEPTH,    PIN_MOTOR1_DEPTH_0,   PIN_MOTOR1_DEPTH_1,   NOT_WORK, FORWARD};
                                                         
motor_t motor_depth_1  = {PIN_CONTROL_DEPTH,    PIN_MOTOR2_DEPTH_0,   PIN_MOTOR2_DEPTH_1,   NOT_WORK, FORWARD};

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

void check_button   (button_t* ptr_button, motor_t* ptr_motor);
void power_on_motor (motor_t* ptr_motor);
void stop_motor     (motor_t* ptr_motor);

//---------------------------------------------------------------------------------------------------------------------------------------------------------------------

void setup() 
{

  //Serial.begin (9600);
  
  pinMode (PIN_BUTTON_FORWARD,  INPUT_PULLUP);
  pinMode (PIN_BUTTON_SIDEWAYS, INPUT_PULLUP);
  pinMode (PIN_BUTTON_DEPTH,    INPUT_PULLUP);
  
  pinMode (PIN_DEBUG,  OUTPUT);

  pinMode (PIN_MOTOR_FORWARD_0, OUTPUT);    //оранжевый
  pinMode (PIN_MOTOR_FORWARD_1, OUTPUT);
  
  pinMode (PIN_MOTOR_SIDEWAYS_0, OUTPUT);   //синий
  pinMode (PIN_MOTOR_SIDEWAYS_1, OUTPUT);

  pinMode (PIN_MOTOR1_DEPTH_0, OUTPUT);     //зелёный
  pinMode (PIN_MOTOR1_DEPTH_1, OUTPUT);

  pinMode (PIN_MOTOR2_DEPTH_0, OUTPUT);     //коричневый
  pinMode (PIN_MOTOR2_DEPTH_1, OUTPUT);
}

void loop() 
{
  check_button (&button_forward,  &motor_forward);
  check_button (&button_sideways, &motor_sideways);
  check_button (&button_depth,    &motor_depth_0);                

  motor_depth_1.mode_of_work = (motor_depth_0.mode_of_work == WORK) ? WORK : NOT_WORK;

  if (motor_depth_1.mode_of_work == NOT_WORK)
  {
    stop_motor (&motor_depth_1);
  }

  
  power_on_motor (&motor_forward);
  power_on_motor (&motor_sideways);
  power_on_motor (&motor_depth_0);
  power_on_motor (&motor_depth_1);
}












void check_button (button_t* ptr_button, motor_t* ptr_motor)
{
  status_of_button_t now_status_of_button = (status_of_button_t) !digitalRead (ptr_button -> pin_of_button);
  
  //ptr_button-> now_status_of_button = now_status_of_button;

  if (               now_status_of_button == PRESSED     && 
      ptr_button -> last_status_of_button == NOT_PRESSED && (millis () - last_time) > TIME_DELAY)
  {
    ptr_button -> last_status_of_button = PRESSED;

    bool mode_of_work =  !((bool) ptr_motor -> mode_of_work);

    ptr_motor -> mode_of_work = (mode_of_work_motors_t) mode_of_work;

    if (mode_of_work == LOW)
    {
      stop_motor (ptr_motor);
    }

    digitalWrite (PIN_DEBUG, mode_of_work);
    last_time = millis ();

    return;
  }

  //---------------------------------------------------------------------------------------------------
  
  if (               now_status_of_button == NOT_PRESSED && 
      ptr_button -> last_status_of_button == PRESSED     && (millis () - last_time) > TIME_DELAY)
  {
    ptr_button -> last_status_of_button = NOT_PRESSED;
    last_time = millis ();

    return;
  }  

  return;
}









void power_on_motor (motor_t* ptr_motor)
{
  if (ptr_motor -> mode_of_work == NOT_WORK) {return;}
  
  int voltage_value = analogRead (ptr_motor -> pin_control_speed); 
  int pwm_speed     = map        (voltage_value, MIN_ANALOG, MAX_ANALOG, MAX_PWM_NEGATIVE, MAX_PWM);
      pwm_speed     = constrain  (pwm_speed, MAX_PWM_NEGATIVE, MAX_PWM);

  //Serial.print ("voltage_value = "); Serial.println (voltage_value);
  //Serial.print ("pwm_speed     = "); Serial.println (pwm_speed);
  //Serial.println ();

  //delay (1000);
  
  if (pwm_speed < MIN_PWM && ptr_motor -> direction == FORWARD)
  {
    stop_motor (ptr_motor);
    
    last_time = millis ();
     
    ptr_motor -> direction = BACK;
    
    unsigned int save_old_value  = ptr_motor -> channel_active;
    ptr_motor -> channel_active  = ptr_motor -> channel_passive;
    ptr_motor -> channel_passive = save_old_value;

    while ((millis () - last_time) > TIME_DELAY_SROP_MOTOR) {}
    
    last_time = millis ();
  }
  
  else if (pwm_speed > MIN_PWM && ptr_motor -> direction == BACK)
  {
    stop_motor (ptr_motor);
    
    last_time = millis ();
     
    ptr_motor -> direction = FORWARD;
    
    unsigned int save_old_value  = ptr_motor -> channel_active;
    ptr_motor -> channel_active  = ptr_motor -> channel_passive;
    ptr_motor -> channel_passive = save_old_value;

    while ((millis () - last_time) > TIME_DELAY_SROP_MOTOR) {}
    
    last_time = millis ();
  }
  
  analogWrite (ptr_motor -> channel_active,  abs (pwm_speed));
  analogWrite (ptr_motor -> channel_passive, MIN_PWM);

  return;
}






void stop_motor (motor_t* ptr_motor)
{
  analogWrite (ptr_motor -> channel_active,  MIN_PWM);
  analogWrite (ptr_motor -> channel_passive, MIN_PWM);

  return;
}
