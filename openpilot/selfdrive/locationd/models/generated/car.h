#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_8748643186571750198);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1399865705584789996);
void car_H_mod_fun(double *state, double *out_7798893401188552426);
void car_f_fun(double *state, double dt, double *out_2172951797253582140);
void car_F_fun(double *state, double dt, double *out_445762059128250025);
void car_h_25(double *state, double *unused, double *out_8430613736071952903);
void car_H_25(double *state, double *unused, double *out_122444631785307379);
void car_h_24(double *state, double *unused, double *out_5605880785707748486);
void car_H_24(double *state, double *unused, double *out_3365659058047226310);
void car_h_30(double *state, double *unused, double *out_537674241187429544);
void car_H_30(double *state, double *unused, double *out_4405251698342300819);
void car_h_26(double *state, double *unused, double *out_3574460292631762229);
void car_H_26(double *state, double *unused, double *out_3619058687088748845);
void car_h_27(double *state, double *unused, double *out_4790223121802273766);
void car_H_27(double *state, double *unused, double *out_6580015010142725730);
void car_h_29(double *state, double *unused, double *out_1152773593548251416);
void car_H_29(double *state, double *unused, double *out_3895020354027908635);
void car_h_28(double *state, double *unused, double *out_4450317831725957783);
void car_H_28(double *state, double *unused, double *out_8977419371097439209);
void car_h_31(double *state, double *unused, double *out_8155419673787447014);
void car_H_31(double *state, double *unused, double *out_4245266789322100321);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}