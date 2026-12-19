#!/bin/sh
# arith runner body: SET passed in $1
cd $HOME/rung3/glslcc || exit 1; S=$1; mkdir -p out/ar_$S; O=out/arith_$S.txt; : > $O
export GLSLEXEC_TEX=$HOME/rung3/glslcc/arith/tex_4x4.txt
echo '## a_sin.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_sin.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_cos.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_cos.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_sin_large.frag' >> $O; GLSLEXEC_UNI='u=10,20.5,31.4,1;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_sin_large.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_tan.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_tan.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_asin_acos_atan.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_asin_acos_atan.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_pow.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_pow.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_exp_log.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_exp_log.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_sqrt_inversesqrt.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_sqrt_inversesqrt.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mod_floor_fract.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_mod_floor_fract.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mod_negative.frag' >> $O; GLSLEXEC_UNI='u=-0.7,0.3,1,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_mod_negative.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_abs_sign.frag' >> $O; GLSLEXEC_UNI='u=-0.3,0.6,-2,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_abs_sign.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_min_max_clamp.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_min_max_clamp.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mix_step_smoothstep.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_mix_step_smoothstep.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_smoothstep_edges.frag' >> $O; GLSLEXEC_UNI='u=0,0.5,1,1.5;w=0.2,0.8,0,0' ./glslexec4 out/ar_$S arith/a_smoothstep_edges.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_vec_dot_cross.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,0.5,0;w=0.6,0.25,0.8,0' ./glslexec4 out/ar_$S arith/a_vec_dot_cross.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_normalize_length_distance.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,0.5,0;w=0.6,0.25,0.8,0' ./glslexec4 out/ar_$S arith/a_normalize_length_distance.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_reflect_refract_faceforward.frag' >> $O; GLSLEXEC_UNI='u=0.6,-0.8,0,0;w=0,1,0,0' ./glslexec4 out/ar_$S arith/a_reflect_refract_faceforward.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mix_vec.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_mix_vec.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_trig_identity.frag' >> $O; GLSLEXEC_UNI='u=0.7,1.1,2.3,0.4;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_trig_identity.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_loop_sum.frag' >> $O; GLSLEXEC_UNI='u=8,0.1,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_loop_sum.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_loop_nested.frag' >> $O; GLSLEXEC_UNI='u=0.02,0,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_loop_nested.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_loop_break.frag' >> $O; GLSLEXEC_UNI='u=0.125,0,0,0;w=0.5,0,0,0' ./glslexec4 out/ar_$S arith/a_loop_break.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_while_newton.frag' >> $O; GLSLEXEC_UNI='u=2,0,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_while_newton.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_loop_continue_mix.frag' >> $O; GLSLEXEC_UNI='u=0.1,0,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_loop_continue_mix.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_dfdx_fragcoord.frag' >> $O; GLSLEXEC_UNI='u=0.5,0,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_dfdx_fragcoord.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_dfdx_constant.frag' >> $O; GLSLEXEC_UNI='u=0.7,0,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_dfdx_constant.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mat2_mul.frag' >> $O; GLSLEXEC_UNI='m=1,0.5,0.25,2;u=0.3,0.7,0,0' ./glslexec4 out/ar_$S arith/a_mat2_mul.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mat3_mul_transpose.frag' >> $O; GLSLEXEC_UNI='m=0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9;u=1,0.5,0.25,0' ./glslexec4 out/ar_$S arith/a_mat3_mul_transpose.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mat4_mul.frag' >> $O; GLSLEXEC_UNI='m=0.05,0.1,0.15,0.2,0.25,0.3,0.35,0.4,0.45,0.5,0.55,0.6,0.65,0.7,0.75,0.8;u=1,0.5,0.25,0.125' ./glslexec4 out/ar_$S arith/a_mat4_mul.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_mat4_mat4.frag' >> $O; GLSLEXEC_UNI='m=0.1,0.2,0.3,0.4,0.5,0.1,0.2,0.3,0.4,0.5,0.1,0.2,0.3,0.4,0.5,0.1;n=0.05,0.2,0.35,0.15,0.3,0.1,0.25,0.05,0.2,0.35,0.15,0.3,0.1,0.25,0.05,0.2;u=1,0.5,0.25,0.125' ./glslexec4 out/ar_$S arith/a_mat4_mat4.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_matrixCompMult_outer.frag' >> $O; GLSLEXEC_UNI='u=0.5,0.25,0,0;w=2,4,0,0' ./glslexec4 out/ar_$S arith/a_matrixCompMult_outer.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_noise1.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,0.5,0.1;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_noise1.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_horner_poly.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_horner_poly.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_long_chain_mul.frag' >> $O; GLSLEXEC_UNI='u=1.01,0.99,1.003,0.997;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_long_chain_mul.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_cancellation.frag' >> $O; GLSLEXEC_UNI='u=0.123456,0.123457,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_cancellation.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_div_rcp.frag' >> $O; GLSLEXEC_UNI='u=3,7,0.3,0.9;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_div_rcp.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_int_ops.frag' >> $O; GLSLEXEC_UNI='u=0,0,0,0;w=0,0,0,0' ./glslexec4 out/ar_$S arith/a_int_ops.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_tex_texel.frag' >> $O; GLSLEXEC_UNI='tex=0' ./glslexec4 out/ar_$S arith/a_tex_texel.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_tex_texel_far.frag' >> $O; GLSLEXEC_UNI='tex=0' ./glslexec4 out/ar_$S arith/a_tex_texel_far.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_tex_scale_bias.frag' >> $O; GLSLEXEC_UNI='tex=0;u=0.5,0.25,0,0' ./glslexec4 out/ar_$S arith/a_tex_scale_bias.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_tex_lod_bias.frag' >> $O; GLSLEXEC_UNI='tex=0' ./glslexec4 out/ar_$S arith/a_tex_lod_bias.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_big_alu_chain.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_big_alu_chain.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_texture_chain_deps.frag' >> $O; GLSLEXEC_UNI='tex=0;u=0.3,0.3,0,0' ./glslexec4 out/ar_$S arith/a_texture_chain_deps.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
echo '## a_branch_nested.frag' >> $O; GLSLEXEC_UNI='u=0.3,0.7,1.5,2;w=0.6,0.25,0.8,0.1' ./glslexec4 out/ar_$S arith/a_branch_nested.frag 2>&1 | grep -a '^render\|^skip\|nonfinite\|rror' | head -3 >> $O
