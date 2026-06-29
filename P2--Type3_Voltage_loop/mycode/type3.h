/****************************************************************************************
  * @file    type3.h
  * @author  Yatao.Lian
  * @version V1.0.0
  * @date    28-Oct-2019
  * @LegalDeclaration ：本文档公司内部公开，禁止外发
	* @Address     广东省深圳市南山区粤海街道科技南12路先健科技大厦25楼
	* @Website www.dialog-semiconductor.com
	* @Copyright   著作权归:深圳市戴泺格技术有限公司所有
*****************************************************************************************/

#ifndef __type3__H__
#define __type3__H__

#include "common.h"

#define pF  (1e-12)
#define nF  (1e-9)
#define uF  (1e-6)

#define om   1.0
#define Kom  1000.0
#define Mom  1000000.0


#define nS   (1e-9)
#define uS   (1e-6)
#define ms   (1e-3)

void type_3_int(void);
void type_3_cal(uint16_t Vout,uint16_t Vref);//TYPE3算法
void type_3_tustin(void);

#endif
