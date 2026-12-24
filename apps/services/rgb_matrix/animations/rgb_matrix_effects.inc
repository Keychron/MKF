// Add your new core rgb matrix effect here, order determines enum order
//18  19 20
#if 0
//#define ENABLE_RGB_MATRIX_ALPHAS_MODS
#define ENABLE_RGB_MATRIX_BREATHING                 //2
//#define ENABLE_RGB_MATRIX_BAND_PINWHEEL_SAT
//#define ENABLE_RGB_MATRIX_BAND_PINWHEEL_VAL
//#define ENABLE_RGB_MATRIX_BAND_SAT
//#define ENABLE_RGB_MATRIX_BAND_SPIRAL_SAT
#define ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL           //3
//#define ENABLE_RGB_MATRIX_BAND_VAL
#define ENABLE_RGB_MATRIX_CYCLE_ALL                 //4
#define ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT          //5
#define ENABLE_RGB_MATRIX_CYCLE_OUT_IN              //8
#define ENABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL         //9
#define ENABLE_RGB_MATRIX_CYCLE_PINWHEEL            //10
#define ENABLE_RGB_MATRIX_CYCLE_SPIRAL              //11
#define ENABLE_RGB_MATRIX_CYCLE_UP_DOWN             //6
#define ENABLE_RGB_MATRIX_DIGITAL_RAIN              //17
#define ENABLE_RGB_MATRIX_DUAL_BEACON               //12
//#define ENABLE_RGB_MATRIX_GRADIENT_LEFT_RIGHT
//#define ENABLE_RGB_MATRIX_GRADIENT_UP_DOWN
//#define ENABLE_RGB_MATRIX_HUE_BREATHING
//#define ENABLE_RGB_MATRIX_HUE_PENDULUM
//#define ENABLE_RGB_MATRIX_HUE_WAVE
#define ENABLE_RGB_MATRIX_JELLYBEAN_RAINDROPS       //14
//#define ENABLE_RGB_MATRIX_PIXEL_FLOW
//#define ENABLE_RGB_MATRIX_PIXEL_FRACTAL
#define ENABLE_RGB_MATRIX_PIXEL_RAIN                //15
#define ENABLE_RGB_MATRIX_RAINBOW_BEACON            //13
#define ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON    //7
//#define ENABLE_RGB_MATRIX_RAINBOW_PINWHEELS
//#define ENABLE_RGB_MATRIX_RAINDROPS
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE            //1
//#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_CROSS
//#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTICROSS
//#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_NEXUS
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS //20
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE     //18
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_WIDE       //19
//#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE
#define ENABLE_RGB_MATRIX_SOLID_SPLASH              //22
//#define ENABLE_RGB_MATRIX_SOLID_MULTISPLASH
#define ENABLE_RGB_MATRIX_SPLASH                    //21
//#define ENABLE_RGB_MATRIX_MULTISPLASH
#define ENABLE_RGB_MATRIX_TYPING_HEATMAP            //16
#endif

#define ENABLE_RGB_MATRIX_SOLID_COLOR               //1
#define ENABLE_RGB_MATRIX_BREATHING                 //2
#define ENABLE_RGB_MATRIX_BAND_SPIRAL_VAL           //3
#define ENABLE_RGB_MATRIX_CYCLE_ALL                 //4
#define ENABLE_RGB_MATRIX_CYCLE_LEFT_RIGHT          //5
#define ENABLE_RGB_MATRIX_CYCLE_UP_DOWN             //6
#define ENABLE_RGB_MATRIX_RAINBOW_MOVING_CHEVRON    //7
#define ENABLE_RGB_MATRIX_CYCLE_OUT_IN              //8
#define ENABLE_RGB_MATRIX_CYCLE_OUT_IN_DUAL         //9
#define ENABLE_RGB_MATRIX_CYCLE_PINWHEEL            //10
#define ENABLE_RGB_MATRIX_CYCLE_SPIRAL              //11
#define ENABLE_RGB_MATRIX_DUAL_BEACON               //12
#define ENABLE_RGB_MATRIX_RAINBOW_BEACON            //13
#define ENABLE_RGB_MATRIX_JELLYBEAN_RAINDROPS       //14
#define ENABLE_RGB_MATRIX_PIXEL_RAIN                //15
#define ENABLE_RGB_MATRIX_TYPING_HEATMAP            //16
#define ENABLE_RGB_MATRIX_DIGITAL_RAIN              //17
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_SIMPLE     //18
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_WIDE       //19
#define ENABLE_RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS //20
#define ENABLE_RGB_MATRIX_SPLASH                    //21
#define ENABLE_RGB_MATRIX_SOLID_SPLASH              //22

#include "solid_color_anim.h"
#include "breathing_anim.h"
#include "colorband_spiral_val_anim.h"
#include "cycle_all_anim.h"
#include "cycle_left_right_anim.h"
#include "cycle_up_down_anim.h"
#include "rainbow_moving_chevron_anim.h"
#include "cycle_out_in_anim.h"
#include "cycle_out_in_dual_anim.h"
#include "cycle_pinwheel_anim.h"
#include "cycle_spiral_anim.h"
#include "dual_beacon_anim.h"
#include "rainbow_beacon_anim.h"
#include "jellybean_raindrops_anim.h"
#include "pixel_rain_anim.h"
#include "typing_heatmap_anim.h"
#include "digital_rain_anim.h"
#include "solid_reactive_simple_anim.h"
#include "solid_reactive_wide.h"
#include "solid_reactive_nexus.h" //20
#include "splash_anim.h"
#include "solid_splash_anim.h"
#include "alpha_mods_anim.h"
#include "gradient_up_down_anim.h"
#include "gradient_left_right_anim.h"
#include "colorband_sat_anim.h"
#include "colorband_val_anim.h"
#include "colorband_pinwheel_sat_anim.h"
#include "colorband_pinwheel_val_anim.h"
#include "colorband_spiral_sat_anim.h"
#include "rainbow_pinwheels_anim.h"
#include "raindrops_anim.h"
#include "hue_breathing_anim.h"
#include "hue_pendulum_anim.h"
#include "hue_wave_anim.h"
#include "pixel_flow_anim.h"
#include "pixel_fractal_anim.h"
#include "solid_reactive_anim.h"
#include "solid_reactive_cross.h"
#include "openrgb_direct_anim.h"
