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
void car_err_fun(double *nom_x, double *delta_x, double *out_511424793927385629);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6163448329517462360);
void car_H_mod_fun(double *state, double *out_3326842674812244598);
void car_f_fun(double *state, double dt, double *out_4506327085111601754);
void car_F_fun(double *state, double dt, double *out_5055257406854330211);
void car_h_25(double *state, double *unused, double *out_8448132961056686898);
void car_H_25(double *state, double *unused, double *out_8440205279061002107);
void car_h_24(double *state, double *unused, double *out_58993753606751529);
void car_H_24(double *state, double *unused, double *out_7833889195643049943);
void car_h_30(double *state, double *unused, double *out_2603511425733650657);
void car_H_30(double *state, double *unused, double *out_5478842464520941311);
void car_h_26(double *state, double *unused, double *out_3642939631726522811);
void car_H_26(double *state, double *unused, double *out_6265035475774493285);
void car_h_27(double *state, double *unused, double *out_873425145191222061);
void car_H_27(double *state, double *unused, double *out_3304079152720516400);
void car_h_29(double *state, double *unused, double *out_7461253071667517224);
void car_H_29(double *state, double *unused, double *out_5989073808835333495);
void car_h_28(double *state, double *unused, double *out_6516155016272178896);
void car_H_28(double *state, double *unused, double *out_7952704080400659746);
void car_h_31(double *state, double *unused, double *out_7989931598898125236);
void car_H_31(double *state, double *unused, double *out_5638827373541141809);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}