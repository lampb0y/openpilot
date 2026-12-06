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
void car_err_fun(double *nom_x, double *delta_x, double *out_3187515749125291757);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4068727972739159387);
void car_H_mod_fun(double *state, double *out_6918432334873070269);
void car_f_fun(double *state, double dt, double *out_7413438667391111577);
void car_F_fun(double *state, double dt, double *out_5070462021869345535);
void car_h_25(double *state, double *unused, double *out_520836065587823427);
void car_H_25(double *state, double *unused, double *out_421409374983040318);
void car_h_24(double *state, double *unused, double *out_624092191527133340);
void car_H_24(double *state, double *unused, double *out_5694903657896052912);
void car_h_30(double *state, double *unused, double *out_9017496746851563419);
void car_H_30(double *state, double *unused, double *out_4106286955144567880);
void car_h_26(double *state, double *unused, double *out_8825931442181510680);
void car_H_26(double *state, double *unused, double *out_3320093943891015906);
void car_h_27(double *state, double *unused, double *out_3414405321577354220);
void car_H_27(double *state, double *unused, double *out_1882692883960624663);
void car_h_29(double *state, double *unused, double *out_4015823479190717774);
void car_H_29(double *state, double *unused, double *out_3596055610830175696);
void car_h_28(double *state, double *unused, double *out_4501131969933818547);
void car_H_28(double *state, double *unused, double *out_8678454627899706270);
void car_h_31(double *state, double *unused, double *out_796030127872329316);
void car_H_31(double *state, double *unused, double *out_3946302046124367382);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}