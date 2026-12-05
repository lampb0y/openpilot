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
void car_err_fun(double *nom_x, double *delta_x, double *out_6616384868718642179);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_377960679515583292);
void car_H_mod_fun(double *state, double *out_932430234778347305);
void car_f_fun(double *state, double dt, double *out_6232129533179808531);
void car_F_fun(double *state, double dt, double *out_7681028633495804261);
void car_h_25(double *state, double *unused, double *out_5217156160477061310);
void car_H_25(double *state, double *unused, double *out_7556939437450225938);
void car_h_24(double *state, double *unused, double *out_2942611377129013137);
void car_H_24(double *state, double *unused, double *out_9201988200390221487);
void car_h_30(double *state, double *unused, double *out_5374342828828190455);
void car_H_30(double *state, double *unused, double *out_8371471677752077051);
void car_h_26(double *state, double *unused, double *out_5977658713504667972);
void car_H_26(double *state, double *unused, double *out_3815436118576169714);
void car_h_27(double *state, double *unused, double *out_4104401945770847649);
void car_H_27(double *state, double *unused, double *out_6147877606568133834);
void car_h_29(double *state, double *unused, double *out_7754514201462408804);
void car_H_29(double *state, double *unused, double *out_7861240333437684867);
void car_h_28(double *state, double *unused, double *out_2151422776188199605);
void car_H_28(double *state, double *unused, double *out_5503104723202336175);
void car_h_31(double *state, double *unused, double *out_1553679065873289626);
void car_H_31(double *state, double *unused, double *out_3189228016342818238);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}