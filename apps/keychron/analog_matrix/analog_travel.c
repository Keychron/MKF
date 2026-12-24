/* Copyright 2024 @ Keychron (https://www.keychron.com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "analog_travel.h"

#include "hpm_common.h"

/* Keep each curve in its own RAM section so unused curves can be discarded. */
#define ANALOG_TRAVEL_FAST(name) ATTR_PLACE_AT(".fast." #name)

static uint16_t traval_full_init_val;
static uint16_t traval_zero_init_val;
switch_param_t *switch_dat;

/* Ciyu Pro Hall. */
#define HALL_CIYU_PRO_A0            125577.46670956409
#define HALL_CIYU_PRO_A1            -13.388858472146296
#define HALL_CIYU_PRO_A2            0.0005772383638787705
#define HALL_CIYU_PRO_A3            -1.2395218747582962e-08
#define HALL_CIYU_PRO_A4            1.3251312169572942e-13
#define HALL_CIYU_PRO_A5            -5.657239781404078e-19

ANALOG_TRAVEL_FAST(hall_curve_polynomial_ciyupro)
uint16_t hall_curve_polynomial_ciyupro(uint16_t x)
{
    double result = HALL_CIYU_PRO_A0 + HALL_CIYU_PRO_A1 * (double)x + HALL_CIYU_PRO_A2 * (double)x * x +
                    HALL_CIYU_PRO_A3 * (double)x * x * x + HALL_CIYU_PRO_A4 * (double)x * x * x * x +
                    HALL_CIYU_PRO_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote Hall. */
#define HALL_GAOTE_A0                23202.667844776362
#define HALL_GAOTE_A1                -2.5540270732281978
#define HALL_GAOTE_A2                0.00012180288379961803
#define HALL_GAOTE_A3                -2.886714269633084e-09
#define HALL_GAOTE_A4                3.386271502452993e-14
#define HALL_GAOTE_A5                -1.5856933962438256e-19

ANALOG_TRAVEL_FAST(hall_curve_polynomial_gaote)
uint16_t hall_curve_polynomial_gaote(uint16_t x)
{
    double result = HALL_GAOTE_A0 + HALL_GAOTE_A1 * (double)x + HALL_GAOTE_A2 * (double)x * x +
                    HALL_GAOTE_A3 * (double)x * x * x + HALL_GAOTE_A4 * (double)x * x * x * x +
                    HALL_GAOTE_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Wanciwang Hall. */
#define HALL_WANCIWANG_A0           71558.43400850588
#define HALL_WANCIWANG_A1           -7.88320876593597
#define HALL_WANCIWANG_A2           0.00035506938709054355
#define HALL_WANCIWANG_A3           -7.961313177804602e-09
#define HALL_WANCIWANG_A4           8.876330429445149e-14
#define HALL_WANCIWANG_A5           -3.9525448465716855e-19

ANALOG_TRAVEL_FAST(hall_curve_polynomial_wanciwang)
uint16_t hall_curve_polynomial_wanciwang(uint16_t x)
{
    double result = HALL_WANCIWANG_A0 + HALL_WANCIWANG_A1 * (double)x + HALL_WANCIWANG_A2 * (double)x * x +
                    HALL_WANCIWANG_A3 * (double)x * x * x + HALL_WANCIWANG_A4 * (double)x * x * x * x +
                    HALL_WANCIWANG_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Yulong Hall. */
#define HALL_YULONG_A0           325441.9341760781
#define HALL_YULONG_A1           -33.46713912801198
#define HALL_YULONG_A2           0.0013817498330443594
#define HALL_YULONG_A3           -2.8475172244875406e-08
#define HALL_YULONG_A4           2.9289823613252564e-13
#define HALL_YULONG_A5           -1.2048559018397705e-18

ANALOG_TRAVEL_FAST(hall_curve_polynomial_yulong)
uint16_t hall_curve_polynomial_yulong(uint16_t x)
{
    double result = HALL_YULONG_A0 + HALL_YULONG_A1 * (double)x + HALL_YULONG_A2 * (double)x * x +
                    HALL_YULONG_A3 * (double)x * x * x + HALL_YULONG_A4 * (double)x * x * x * x +
                    HALL_YULONG_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Baima Hall. */
#define HALL_BAIMA_A0                191941.1594569174
#define HALL_BAIMA_A1                -20.264743309670767
#define HALL_BAIMA_A2                0.0008629900975063088
#define HALL_BAIMA_A3                -1.8344920015570402e-08
#define HALL_BAIMA_A4                1.9459459766440878e-13
#define HALL_BAIMA_A5                -8.256966735380973e-19

ANALOG_TRAVEL_FAST(hall_curve_polynomial_baima)
uint16_t hall_curve_polynomial_baima(uint16_t x)
{
    double result = HALL_BAIMA_A0 + HALL_BAIMA_A1 * (double)x + HALL_BAIMA_A2 * (double)x * x +
                    HALL_BAIMA_A3 * (double)x * x * x + HALL_BAIMA_A4 * (double)x * x * x * x +
                    HALL_BAIMA_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote Hall (005RT). */
#define HALL_GAOTE_005RT_A0                46377.47345522744
#define HALL_GAOTE_005RT_A1                -5.1050293903743125
#define HALL_GAOTE_005RT_A2                0.00024347616885073595
#define HALL_GAOTE_005RT_A3                -5.770687841734708e-09
#define HALL_GAOTE_005RT_A4                6.769680681988579e-14
#define HALL_GAOTE_005RT_A5                -3.170205013310186e-19

ANALOG_TRAVEL_FAST(hall_curve_polynomial_gaote_005RT)
uint16_t hall_curve_polynomial_gaote_005RT(uint16_t x)
{
    double result = HALL_GAOTE_005RT_A0 + HALL_GAOTE_005RT_A1 * (double)x + HALL_GAOTE_005RT_A2 * (double)x * x +
                    HALL_GAOTE_005RT_A3 * (double)x * x * x + HALL_GAOTE_005RT_A4 * (double)x * x * x * x +
                    HALL_GAOTE_005RT_A5 * (double)x * x * x * x * x;

    result = result * 5;
    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Ciyu Pro Hall (005RT). */
#define HALL_CIYU_PRO_005RT_A0            251191.37563068353
#define HALL_CIYU_PRO_005RT_A1            -26.781492879636787
#define HALL_CIYU_PRO_005RT_A2            0.00115463188145271
#define HALL_CIYU_PRO_005RT_A3            -2.4793598475864276e-08
#define HALL_CIYU_PRO_005RT_A4            2.650581821517074e-13
#define HALL_CIYU_PRO_005RT_A5            -1.131576032738433e-18

ANALOG_TRAVEL_FAST(hall_curve_polynomial_ciyupro_005RT)
uint16_t hall_curve_polynomial_ciyupro_005RT(uint16_t x)
{
    double result = HALL_CIYU_PRO_005RT_A0 + HALL_CIYU_PRO_005RT_A1 * (double)x +
                    HALL_CIYU_PRO_005RT_A2 * (double)x * x + HALL_CIYU_PRO_005RT_A3 * (double)x * x * x +
                    HALL_CIYU_PRO_005RT_A4 * (double)x * x * x * x + HALL_CIYU_PRO_005RT_A5 * (double)x * x * x * x * x;

    result = result * 5;
    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Wanciwang Hall (005RT). */
#define HALL_WANCIWANG_005RT_A0           143081.06236324535
#define HALL_WANCIWANG_005RT_A1           -15.762585288346116
#define HALL_WANCIWANG_005RT_A2           0.0007099762659286356
#define HALL_WANCIWANG_005RT_A3           -1.5919212577675537e-08
#define HALL_WANCIWANG_005RT_A4           1.7749107303796076e-13
#define HALL_WANCIWANG_005RT_A5           -7.903622807309152e-19

ANALOG_TRAVEL_FAST(hall_curve_polynomial_wanciwang_005RT)
uint16_t hall_curve_polynomial_wanciwang_005RT(uint16_t x)
{
    double result = HALL_WANCIWANG_005RT_A0 + HALL_WANCIWANG_005RT_A1 * (double)x +
                    HALL_WANCIWANG_005RT_A2 * (double)x * x + HALL_WANCIWANG_005RT_A3 * (double)x * x * x +
                    HALL_WANCIWANG_005RT_A4 * (double)x * x * x * x +
                    HALL_WANCIWANG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Yulong Hall (005RT). */
#define HALL_YULONG_005RT_A0           651030.9823817946
#define HALL_YULONG_005RT_A1           -66.94903512222066
#define HALL_YULONG_005RT_A2           0.002764088872799599
#define HALL_YULONG_005RT_A3           -5.6962050493471615e-08
#define HALL_YULONG_005RT_A4           5.859122032485086e-13
#define HALL_YULONG_005RT_A5           -2.4101673372756473e-18

ANALOG_TRAVEL_FAST(hall_curve_polynomial_yulong_005RT)
uint16_t hall_curve_polynomial_yulong_005RT(uint16_t x)
{
    double result = HALL_YULONG_005RT_A0 + HALL_YULONG_005RT_A1 * (double)x + HALL_YULONG_005RT_A2 * (double)x * x +
                    HALL_YULONG_005RT_A3 * (double)x * x * x + HALL_YULONG_005RT_A4 * (double)x * x * x * x +
                    HALL_YULONG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Ciyu Pro TMR. */
#define TMR_CIYU_PRO_A0            4271.014633199683
#define TMR_CIYU_PRO_A1            -0.47282523952159566
#define TMR_CIYU_PRO_A2            3.5001746662456086e-05
#define TMR_CIYU_PRO_A3            -1.3154685628873875e-09
#define TMR_CIYU_PRO_A4            2.4086519574254534e-14
#define TMR_CIYU_PRO_A5            -1.7662431411088636e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_ciyupro)
uint16_t tmr_curve_polynomial_ciyupro(uint16_t x)
{
    double result = TMR_CIYU_PRO_A0 + TMR_CIYU_PRO_A1 * (double)x + TMR_CIYU_PRO_A2 * (double)x * x +
                    TMR_CIYU_PRO_A3 * (double)x * x * x + TMR_CIYU_PRO_A4 * (double)x * x * x * x +
                    TMR_CIYU_PRO_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote TMR. */
#define TMR_GAOTE_A0                3543.8745986388653
#define TMR_GAOTE_A1                -0.3508944499803175
#define TMR_GAOTE_A2                2.7904088559558367e-05
#define TMR_GAOTE_A3                -1.1323419928619666e-09
#define TMR_GAOTE_A4                2.204793294015318e-14
#define TMR_GAOTE_A5                -1.704359892821573e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_gaote)
uint16_t tmr_curve_polynomial_gaote(uint16_t x)
{
    double result = TMR_GAOTE_A0 + TMR_GAOTE_A1 * (double)x + TMR_GAOTE_A2 * (double)x * x +
                    TMR_GAOTE_A3 * (double)x * x * x + TMR_GAOTE_A4 * (double)x * x * x * x +
                    TMR_GAOTE_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Ciyu Gaming TMR. */
#define TMR_CIYU_GAMING_A0           4534.784888992173
#define TMR_CIYU_GAMING_A1           -0.5242209299939393
#define TMR_CIYU_GAMING_A2           3.882077107980753e-05
#define TMR_CIYU_GAMING_A3           -1.452007909565882e-09
#define TMR_CIYU_GAMING_A4           2.6438436230827624e-14
#define TMR_CIYU_GAMING_A5           -1.9193240912889422e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_ciyu_gaming)
uint16_t tmr_curve_polynomial_ciyu_gaming(uint16_t x)
{
    double result = TMR_CIYU_GAMING_A0 + TMR_CIYU_GAMING_A1 * (double)x + TMR_CIYU_GAMING_A2 * (double)x * x +
                    TMR_CIYU_GAMING_A3 * (double)x * x * x + TMR_CIYU_GAMING_A4 * (double)x * x * x * x +
                    TMR_CIYU_GAMING_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Wanciwang TMR. */
#define TMR_WANCIWANG_A0           4460.997968285678
#define TMR_WANCIWANG_A1           -0.49965582206407544
#define TMR_WANCIWANG_A2           3.671552389943703e-05
#define TMR_WANCIWANG_A3           -1.3677609838693086e-09
#define TMR_WANCIWANG_A4           2.4852362487206402e-14
#define TMR_WANCIWANG_A5           -1.8100626703643455e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_wanciwang)
uint16_t tmr_curve_polynomial_wanciwang(uint16_t x)
{
    double result = TMR_WANCIWANG_A0 + TMR_WANCIWANG_A1 * (double)x + TMR_WANCIWANG_A2 * (double)x * x +
                    TMR_WANCIWANG_A3 * (double)x * x * x + TMR_WANCIWANG_A4 * (double)x * x * x * x +
                    TMR_WANCIWANG_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Yulong TMR. */
#define TMR_YULONG_A0           42667.89476168149
#define TMR_YULONG_A1           -6.096516992960775
#define TMR_YULONG_A2           0.0003622865968258494
#define TMR_YULONG_A3           -1.0746294294875865e-08
#define TMR_YULONG_A4           1.5866520545923717e-13
#define TMR_YULONG_A5           -9.381232518323816e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_yulong)
uint16_t tmr_curve_polynomial_yulong(uint16_t x)
{
    double result = TMR_YULONG_A0 + TMR_YULONG_A1 * (double)x + TMR_YULONG_A2 * (double)x * x +
                    TMR_YULONG_A3 * (double)x * x * x + TMR_YULONG_A4 * (double)x * x * x * x +
                    TMR_YULONG_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote side TMR. */
#define SIDE_TMR_GAOTE_A0                153889.51022357147
#define SIDE_TMR_GAOTE_A1                -23.566411503766727
#define SIDE_TMR_GAOTE_A2                0.001463688956090504
#define SIDE_TMR_GAOTE_A3                -4.54755289201976e-08
#define SIDE_TMR_GAOTE_A4                7.062290893690347e-13
#define SIDE_TMR_GAOTE_A5                -4.4014465498874296e-18

ANALOG_TRAVEL_FAST(side_tmr_curve_polynomial_gaote)
uint16_t side_tmr_curve_polynomial_gaote(uint16_t x)
{
    double result = SIDE_TMR_GAOTE_A0 + SIDE_TMR_GAOTE_A1 * (double)x + SIDE_TMR_GAOTE_A2 * (double)x * x +
                    SIDE_TMR_GAOTE_A3 * (double)x * x * x + SIDE_TMR_GAOTE_A4 * (double)x * x * x * x +
                    SIDE_TMR_GAOTE_A5 * (double)x * x * x * x * x;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote TMR (005RT). */
#define TMR_GAOTE_005RT_A0                7087.818693213255
#define TMR_GAOTE_005RT_A1                -0.7018025619567161
#define TMR_GAOTE_005RT_A2                5.5809206624371476e-05
#define TMR_GAOTE_005RT_A3                -2.264721191876916e-09
#define TMR_GAOTE_005RT_A4                4.4096512886403814e-14
#define TMR_GAOTE_005RT_A5                -3.408763270425132e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_gaote_005RT)
uint16_t tmr_curve_polynomial_gaote_005RT(uint16_t x)
{
    double result = TMR_GAOTE_005RT_A0 + TMR_GAOTE_005RT_A1 * (double)x + TMR_GAOTE_005RT_A2 * (double)x * x +
                    TMR_GAOTE_005RT_A3 * (double)x * x * x + TMR_GAOTE_005RT_A4 * (double)x * x * x * x +
                    TMR_GAOTE_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Yulong TMR (005RT). */
#define TMR_YULONG_005RT_A0                94006.22037761973
#define TMR_YULONG_005RT_A1                -13.470482599005196
#define TMR_YULONG_005RT_A2                0.000799155504826841
#define TMR_YULONG_005RT_A3                -2.364970630225606e-08
#define TMR_YULONG_005RT_A4                3.4824267718174376e-13
#define TMR_YULONG_005RT_A5                -2.0518741310553837e-18

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_yulong_005RT)
uint16_t tmr_curve_polynomial_yulong_005RT(uint16_t x)
{
    double result = TMR_YULONG_005RT_A0 + TMR_YULONG_005RT_A1 * (double)x + TMR_YULONG_005RT_A2 * (double)x * x +
                    TMR_YULONG_005RT_A3 * (double)x * x * x + TMR_YULONG_005RT_A4 * (double)x * x * x * x +
                    TMR_YULONG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Wanciwang TMR (005RT). */
#define TMR_WANCIWANG_005RT_A0                8921.995109130832
#define TMR_WANCIWANG_005RT_A1                -0.9993114982351678
#define TMR_WANCIWANG_005RT_A2                7.343103790463497e-05
#define TMR_WANCIWANG_005RT_A3                -2.735521643914706e-09
#define TMR_WANCIWANG_005RT_A4                4.970471983902365e-14
#define TMR_WANCIWANG_005RT_A5                -3.62012502383132e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_wanciwang_005RT)
uint16_t tmr_curve_polynomial_wanciwang_005RT(uint16_t x)
{
    double result = TMR_WANCIWANG_005RT_A0 + TMR_WANCIWANG_005RT_A1 * (double)x +
                    TMR_WANCIWANG_005RT_A2 * (double)x * x + TMR_WANCIWANG_005RT_A3 * (double)x * x * x +
                    TMR_WANCIWANG_005RT_A4 * (double)x * x * x * x + TMR_WANCIWANG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Ciyu Gaming TMR (005RT). */
#define TMR_CIYUGAMING_005RT_A0                9069.37031398441
#define TMR_CIYUGAMING_005RT_A1                -1.0484055354359856
#define TMR_CIYUGAMING_005RT_A2                7.763900003609808e-05
#define TMR_CIYUGAMING_005RT_A3                -2.9039300709857007e-09
#define TMR_CIYUGAMING_005RT_A4                5.287547323708525e-14
#define TMR_CIYUGAMING_005RT_A5                -3.838559501234019e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_ciyugaming_005RT)
uint16_t tmr_curve_polynomial_ciyugaming_005RT(uint16_t x)
{
    double result = TMR_CIYUGAMING_005RT_A0 + TMR_CIYUGAMING_005RT_A1 * (double)x +
                    TMR_CIYUGAMING_005RT_A2 * (double)x * x + TMR_CIYUGAMING_005RT_A3 * (double)x * x * x +
                    TMR_CIYUGAMING_005RT_A4 * (double)x * x * x * x +
                    TMR_CIYUGAMING_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Baima Hall (005RT). */
#define HALL_BAIMA_005RT_A0                383995.3344576137
#define HALL_BAIMA_005RT_A1                -40.54092916967008
#define HALL_BAIMA_005RT_A2                0.001726440812709604
#define HALL_BAIMA_005RT_A3                -3.6699056377302284e-08
#define HALL_BAIMA_005RT_A4                3.892808689660113e-13
#define HALL_BAIMA_005RT_A5                -1.6517560593962814e-18

ANALOG_TRAVEL_FAST(hall_curve_polynomial_baima_005RT)
uint16_t hall_curve_polynomial_baima_005RT(uint16_t x)
{
    double result = HALL_BAIMA_005RT_A0 + HALL_BAIMA_005RT_A1 * (double)x + HALL_BAIMA_005RT_A2 * (double)x * x +
                    HALL_BAIMA_005RT_A3 * (double)x * x * x + HALL_BAIMA_005RT_A4 * (double)x * x * x * x +
                    HALL_BAIMA_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote CY101 (005RT). */
#define CY101_GAOTE_005RT_A0                132669.33978614333
#define CY101_GAOTE_005RT_A1                -16.2243979123868
#define CY101_GAOTE_005RT_A2                0.0008140242952415682
#define CY101_GAOTE_005RT_A3                -2.0350771074277667e-08
#define CY101_GAOTE_005RT_A4                2.531527716321707e-13
#define CY101_GAOTE_005RT_A5                -1.2582575688978298e-18

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_gaote_005RT)
uint16_t cy101_curve_polynomial_gaote_005RT(uint16_t x)
{
    double result = CY101_GAOTE_005RT_A0 + CY101_GAOTE_005RT_A1 * (double)x + CY101_GAOTE_005RT_A2 * (double)x * x +
                    CY101_GAOTE_005RT_A3 * (double)x * x * x + CY101_GAOTE_005RT_A4 * (double)x * x * x * x +
                    CY101_GAOTE_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}
/* Ciyu CY101 (005RT). */
#define CY101_CIYU_005RT_A0                403631.3405525124
#define CY101_CIYU_005RT_A1                -47.349577251834596
#define CY101_CIYU_005RT_A2                0.002244478991714543
#define CY101_CIYU_005RT_A3                -5.3215612974310553e-08
#define CY101_CIYU_005RT_A4                6.309422766729899e-13
#define CY101_CIYU_005RT_A5                -2.998789410817489e-18

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_ciyu_005RT)
uint16_t cy101_curve_polynomial_ciyu_005RT(uint16_t x)
{
    double result = CY101_CIYU_005RT_A0 + CY101_CIYU_005RT_A1 * (double)x + CY101_CIYU_005RT_A2 * (double)x * x +
                    CY101_CIYU_005RT_A3 * (double)x * x * x + CY101_CIYU_005RT_A4 * (double)x * x * x * x +
                    CY101_CIYU_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}
/* Wanciwang CY101 (005RT). */
#define CY101_WANCIWANG_005RT_A0                538994.8836748925
#define CY101_WANCIWANG_005RT_A1                -61.28231871430987
#define CY101_WANCIWANG_005RT_A2                0.002800508296761
#define CY101_WANCIWANG_005RT_A3                -6.384832258329706e-08
#define CY101_WANCIWANG_005RT_A4                7.261193669494157e-13
#define CY101_WANCIWANG_005RT_A5                -3.3005055846277236e-18

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_wanciwang_005RT)
uint16_t cy101_curve_polynomial_wanciwang_005RT(uint16_t x)
{
    double result = CY101_WANCIWANG_005RT_A0 + CY101_WANCIWANG_005RT_A1 * (double)x +
                    CY101_WANCIWANG_005RT_A2 * (double)x * x + CY101_WANCIWANG_005RT_A3 * (double)x * x * x +
                    CY101_WANCIWANG_005RT_A4 * (double)x * x * x * x +
                    CY101_WANCIWANG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}
/* Yulong CY101 (005RT). */
#define CY101_YULONG_005RT_A0                2195749.9859094764
#define CY101_YULONG_005RT_A1                -228.61113057221047
#define CY101_YULONG_005RT_A2                0.009532080525709818
#define CY101_YULONG_005RT_A3                -1.9864592300226632e-07
#define CY101_YULONG_005RT_A4                2.069393205437113e-12
#define CY101_YULONG_005RT_A5                -8.627750051096412e-18

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_yulong_005RT)
uint16_t cy101_curve_polynomial_yulong_005RT(uint16_t x)
{
    double result = CY101_YULONG_005RT_A0 + CY101_YULONG_005RT_A1 * (double)x + CY101_YULONG_005RT_A2 * (double)x * x +
                    CY101_YULONG_005RT_A3 * (double)x * x * x + CY101_YULONG_005RT_A4 * (double)x * x * x * x +
                    CY101_YULONG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}
/* Baima CY101 (005RT). */
#define CY101_BAIMA_005RT_A0                386963.068619776
#define CY101_BAIMA_005RT_A1                -49.009884046793594
#define CY101_BAIMA_005RT_A2                0.002500633391034118
#define CY101_BAIMA_005RT_A3                -6.361202258006428e-08
#define CY101_BAIMA_005RT_A4                8.065145146848476e-13
#define CY101_BAIMA_005RT_A5                -4.0854088551472845e-18

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_baima_005RT)
uint16_t cy101_curve_polynomial_baima_005RT(uint16_t x)
{
    double result = CY101_BAIMA_005RT_A0 + CY101_BAIMA_005RT_A1 * (double)x + CY101_BAIMA_005RT_A2 * (double)x * x +
                    CY101_BAIMA_005RT_A3 * (double)x * x * x + CY101_BAIMA_005RT_A4 * (double)x * x * x * x +
                    CY101_BAIMA_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote CY101 variant 1 (005RT). */
#define CY101_GAOTE_1_005RT_A0                71697.33013605376
#define CY101_GAOTE_1_005RT_A1                -9.233920592929424
#define CY101_GAOTE_1_005RT_A2                0.0004999801368807807
#define CY101_GAOTE_1_005RT_A3                -1.3482918179331651e-08
#define CY101_GAOTE_1_005RT_A4                1.804816178842191e-13
#define CY101_GAOTE_1_005RT_A5                -9.645529013644652e-19

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_gaote_1_005RT)
uint16_t cy101_curve_polynomial_gaote_1_005RT(uint16_t x)
{
    double result = CY101_GAOTE_1_005RT_A0 + CY101_GAOTE_1_005RT_A1 * (double)x +
                    CY101_GAOTE_1_005RT_A2 * (double)x * x + CY101_GAOTE_1_005RT_A3 * (double)x * x * x +
                    CY101_GAOTE_1_005RT_A4 * (double)x * x * x * x + CY101_GAOTE_1_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Integrated Hall switch (005RT). */
#if defined(ANALOG_TRAVEL_LEGACY_IHSW)
#define IHSW_005RT_A0 4039.025244766845
#define IHSW_005RT_A1 -0.11097866465332312
#define IHSW_005RT_A2 3.921554611633702e-06
#define IHSW_005RT_A3 -1.379578184845221e-10
#define IHSW_005RT_A4 2.17957883121612e-15
#define IHSW_005RT_A5 -1.299548273384588e-20
#else
#define IHSW_005RT_A0                4488.511034587815
#define IHSW_005RT_A1                -0.1695118244317616
#define IHSW_005RT_A2                7.647131122106858e-06
#define IHSW_005RT_A3                -2.864087715665265e-10
#define IHSW_005RT_A4                5.011029189101439e-15
#define IHSW_005RT_A5                -3.324472354740533e-20
#endif

ANALOG_TRAVEL_FAST(curve_polynomial_ihsw1_005RT)
uint16_t curve_polynomial_ihsw1_005RT(uint16_t x)
{
    double result = IHSW_005RT_A0 + IHSW_005RT_A1 * (double)x + IHSW_005RT_A2 * (double)x * x +
                    IHSW_005RT_A3 * (double)x * x * x + IHSW_005RT_A4 * (double)x * x * x * x +
                    IHSW_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Gaote CY101 variant 1 with a spacer (005RT). */
#define CY101_GAOTE_1_ADDPAD_005RT_A0                302843.88671730837
#define CY101_GAOTE_1_ADDPAD_005RT_A1                -36.34033902915738
#define CY101_GAOTE_1_ADDPAD_005RT_A2                0.00176408730476617
#define CY101_GAOTE_1_ADDPAD_005RT_A3                -4.275143891205609e-08
#define CY101_GAOTE_1_ADDPAD_005RT_A4                5.170197107364385e-13
#define CY101_GAOTE_1_ADDPAD_005RT_A5                -2.5019612194852373e-18

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_gaote_1_addpad_005RT)
uint16_t cy101_curve_polynomial_gaote_1_addpad_005RT(uint16_t x)
{
    double result = CY101_GAOTE_1_ADDPAD_005RT_A0 + CY101_GAOTE_1_ADDPAD_005RT_A1 * (double)x +
                    CY101_GAOTE_1_ADDPAD_005RT_A2 * (double)x * x + CY101_GAOTE_1_ADDPAD_005RT_A3 * (double)x * x * x +
                    CY101_GAOTE_1_ADDPAD_005RT_A4 * (double)x * x * x * x +
                    CY101_GAOTE_1_ADDPAD_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Baibing Hall (005RT). */
#define CY101_BAIBING_005RT_A0                195446.66892318137
#define CY101_BAIBING_005RT_A1                -21.081578172018585
#define CY101_BAIBING_005RT_A2                0.0009241909858351296
#define CY101_BAIBING_005RT_A3                -2.0186661623473905e-08
#define CY101_BAIBING_005RT_A4                2.195291081217952e-13
#define CY101_BAIBING_005RT_A5                -9.536975446095007e-19

ANALOG_TRAVEL_FAST(hall_curve_polynomial_baibing_005RT)
uint16_t hall_curve_polynomial_baibing_005RT(uint16_t x)
{
    double result = CY101_BAIBING_005RT_A0 + CY101_BAIBING_005RT_A1 * (double)x +
                    CY101_BAIBING_005RT_A2 * (double)x * x + CY101_BAIBING_005RT_A3 * (double)x * x * x +
                    CY101_BAIBING_005RT_A4 * (double)x * x * x * x + CY101_BAIBING_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Banana TMR (005RT). */
#define TMR_BANANA_005RT_A0                23761.594979773974
#define TMR_BANANA_005RT_A1                -3.418058823966302
#define TMR_BANANA_005RT_A2                0.00022992682132257045
#define TMR_BANANA_005RT_A3                -7.682742152869547e-09
#define TMR_BANANA_005RT_A4                1.2620172154269263e-13
#define TMR_BANANA_005RT_A5                -8.252349792953315e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_banana_005RT)
uint16_t tmr_curve_polynomial_banana_005RT(uint16_t x)
{
    double result = TMR_BANANA_005RT_A0 + TMR_BANANA_005RT_A1 * (double)x + TMR_BANANA_005RT_A2 * (double)x * x +
                    TMR_BANANA_005RT_A3 * (double)x * x * x + TMR_BANANA_005RT_A4 * (double)x * x * x * x +
                    TMR_BANANA_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Xingtong CY101 (005RT). */
#define CY101_XINGTONG_005RT_A0                282641.40904963395
#define CY101_XINGTONG_005RT_A1                -32.00440289506632
#define CY101_XINGTONG_005RT_A2                0.0014688227560585147
#define CY101_XINGTONG_005RT_A3                -3.367569319149894e-08
#define CY101_XINGTONG_005RT_A4                3.85550134693911e-13
#define CY101_XINGTONG_005RT_A5                -1.767903264793989e-18

ANALOG_TRAVEL_FAST(cy101_curve_polynomial_xingtong_005RT)
uint16_t cy101_curve_polynomial_xingtong_005RT(uint16_t x)
{
    double result = CY101_XINGTONG_005RT_A0 + CY101_XINGTONG_005RT_A1 * (double)x +
                    CY101_XINGTONG_005RT_A2 * (double)x * x + CY101_XINGTONG_005RT_A3 * (double)x * x * x +
                    CY101_XINGTONG_005RT_A4 * (double)x * x * x * x +
                    CY101_XINGTONG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Xingtong TMR (005RT). */
#define TMR_XINGTONG_005RT_A0                25768.45126568453
#define TMR_XINGTONG_005RT_A1                -3.6974449147923583
#define TMR_XINGTONG_005RT_A2                0.0002468437001217576
#define TMR_XINGTONG_005RT_A3                -8.206545876339378e-09
#define TMR_XINGTONG_005RT_A4                1.3447618664776953e-13
#define TMR_XINGTONG_005RT_A5                -8.777030820972544e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_xingtong_005RT)
uint16_t tmr_curve_polynomial_xingtong_005RT(uint16_t x)
{
    double result = TMR_XINGTONG_005RT_A0 + TMR_XINGTONG_005RT_A1 * (double)x + TMR_XINGTONG_005RT_A2 * (double)x * x +
                    TMR_XINGTONG_005RT_A3 * (double)x * x * x + TMR_XINGTONG_005RT_A4 * (double)x * x * x * x +
                    TMR_XINGTONG_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Hongzhou silent TMR (005RT). */
#define TMR_HONGZHOU_005RT_A0                28859.944126740626
#define TMR_HONGZHOU_005RT_A1                -4.0323535123110235
#define TMR_HONGZHOU_005RT_A2                0.0002575613024064122
#define TMR_HONGZHOU_005RT_A3                -8.226038174566948e-09
#define TMR_HONGZHOU_005RT_A4                1.302336643127633e-13
#define TMR_HONGZHOU_005RT_A5                -8.261212699870598e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_hongzhou_005RT)
uint16_t tmr_curve_polynomial_hongzhou_005RT(uint16_t x)
{
    double result = TMR_HONGZHOU_005RT_A0 + TMR_HONGZHOU_005RT_A1 * (double)x + TMR_HONGZHOU_005RT_A2 * (double)x * x +
                    TMR_HONGZHOU_005RT_A3 * (double)x * x * x + TMR_HONGZHOU_005RT_A4 * (double)x * x * x * x +
                    TMR_HONGZHOU_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Banana Qingning TMR (005RT). */
#define TMR_BANANA_QINGNING_005RT_A0                13177.498028373817
#define TMR_BANANA_QINGNING_005RT_A1                -1.7263628372347022
#define TMR_BANANA_QINGNING_005RT_A2                0.00012320400502384448
#define TMR_BANANA_QINGNING_005RT_A3                -4.3977478209575495e-09
#define TMR_BANANA_QINGNING_005RT_A4                7.667738820660267e-14
#define TMR_BANANA_QINGNING_005RT_A5                -5.318069149826858e-19

ANALOG_TRAVEL_FAST(tmr_curve_polynomial_banana_qingning_005RT)
uint16_t tmr_curve_polynomial_banana_qingning_005RT(uint16_t x)
{
    double result = TMR_BANANA_QINGNING_005RT_A0 + TMR_BANANA_QINGNING_005RT_A1 * (double)x +
                    TMR_BANANA_QINGNING_005RT_A2 * (double)x * x + TMR_BANANA_QINGNING_005RT_A3 * (double)x * x * x +
                    TMR_BANANA_QINGNING_005RT_A4 * (double)x * x * x * x +
                    TMR_BANANA_QINGNING_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Xingtong CY101 at 3.4 V with a spacer (005RT). */
#define CY101_3P4V_XINGTONG_ADDPAD_005RT_A0                545180.5540858705
#define CY101_3P4V_XINGTONG_ADDPAD_005RT_A1                -68.14885239499837
#define CY101_3P4V_XINGTONG_ADDPAD_005RT_A2                0.0034303257696800355
#define CY101_3P4V_XINGTONG_ADDPAD_005RT_A3                -8.628182192369058e-08
#define CY101_3P4V_XINGTONG_ADDPAD_005RT_A4                1.0844549486262137e-12
#define CY101_3P4V_XINGTONG_ADDPAD_005RT_A5                -5.4583491687999515e-18

ANALOG_TRAVEL_FAST(cy101_3p4v_curve_polynomial_xingtong_addpad_005RT)
uint16_t cy101_3p4v_curve_polynomial_xingtong_addpad_005RT(uint16_t x)
{
    double result = CY101_3P4V_XINGTONG_ADDPAD_005RT_A0 + CY101_3P4V_XINGTONG_ADDPAD_005RT_A1 * (double)x +
                    CY101_3P4V_XINGTONG_ADDPAD_005RT_A2 * (double)x * x +
                    CY101_3P4V_XINGTONG_ADDPAD_005RT_A3 * (double)x * x * x +
                    CY101_3P4V_XINGTONG_ADDPAD_005RT_A4 * (double)x * x * x * x +
                    CY101_3P4V_XINGTONG_ADDPAD_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Ciyu CY101 at 3.4 V with a spacer (005RT). */
#define CY101_3P4V_CIYU_ADDPAD_005RT_A0                983524.7595642307
#define CY101_3P4V_CIYU_ADDPAD_005RT_A1                -119.11440262256853
#define CY101_3P4V_CIYU_ADDPAD_005RT_A2                0.005781689881986944
#define CY101_3P4V_CIYU_ADDPAD_005RT_A3                -1.4005490140786545e-07
#define CY101_3P4V_CIYU_ADDPAD_005RT_A4                1.6932455075161563e-12
#define CY101_3P4V_CIYU_ADDPAD_005RT_A5                -8.18307220834833e-18

ANALOG_TRAVEL_FAST(cy101_3p4v_curve_polynomial_ciyu_addpad_005RT)
uint16_t cy101_3p4v_curve_polynomial_ciyu_addpad_005RT(uint16_t x)
{
    double result = CY101_3P4V_CIYU_ADDPAD_005RT_A0 + CY101_3P4V_CIYU_ADDPAD_005RT_A1 * (double)x +
                    CY101_3P4V_CIYU_ADDPAD_005RT_A2 * (double)x * x +
                    CY101_3P4V_CIYU_ADDPAD_005RT_A3 * (double)x * x * x +
                    CY101_3P4V_CIYU_ADDPAD_005RT_A4 * (double)x * x * x * x +
                    CY101_3P4V_CIYU_ADDPAD_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Wanciwang CY101 at 3.4 V with a spacer (005RT). */
#define CY101_3P4V_WANCIWANG_ADDPAD_005RT_A0                731347.2096608402
#define CY101_3P4V_WANCIWANG_ADDPAD_005RT_A1                -89.59530201212222
#define CY101_3P4V_WANCIWANG_ADDPAD_005RT_A2                0.004404690354800014
#define CY101_3P4V_WANCIWANG_ADDPAD_005RT_A3                -1.0805803768241625e-07
#define CY101_3P4V_WANCIWANG_ADDPAD_005RT_A4                1.322938974166109e-12
#define CY101_3P4V_WANCIWANG_ADDPAD_005RT_A5                -6.4758035732967534e-18

ANALOG_TRAVEL_FAST(cy101_3p4v_curve_polynomial_wanciwang_addpad_005RT)
uint16_t cy101_3p4v_curve_polynomial_wanciwang_addpad_005RT(uint16_t x)
{
    double result = CY101_3P4V_WANCIWANG_ADDPAD_005RT_A0 + CY101_3P4V_WANCIWANG_ADDPAD_005RT_A1 * (double)x +
                    CY101_3P4V_WANCIWANG_ADDPAD_005RT_A2 * (double)x * x +
                    CY101_3P4V_WANCIWANG_ADDPAD_005RT_A3 * (double)x * x * x +
                    CY101_3P4V_WANCIWANG_ADDPAD_005RT_A4 * (double)x * x * x * x +
                    CY101_3P4V_WANCIWANG_ADDPAD_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Yulong CY101 at 3.4 V with a spacer (005RT). */
#define CY101_3P4V_YULONG_ADDPAD_005RT_A0                3710049.733688145
#define CY101_3P4V_YULONG_ADDPAD_005RT_A1                -424.98425041572443
#define CY101_3P4V_YULONG_ADDPAD_005RT_A2                0.01947531705688269
#define CY101_3P4V_YULONG_ADDPAD_005RT_A3                -4.458608682826633e-07
#define CY101_3P4V_YULONG_ADDPAD_005RT_A4                5.0998766399124706e-12
#define CY101_3P4V_YULONG_ADDPAD_005RT_A5                -2.332795484728345e-17

ANALOG_TRAVEL_FAST(cy101_3p4v_curve_polynomial_yulong_addpad_005RT)
uint16_t cy101_3p4v_curve_polynomial_yulong_addpad_005RT(uint16_t x)
{
    double result = CY101_3P4V_YULONG_ADDPAD_005RT_A0 + CY101_3P4V_YULONG_ADDPAD_005RT_A1 * (double)x +
                    CY101_3P4V_YULONG_ADDPAD_005RT_A2 * (double)x * x +
                    CY101_3P4V_YULONG_ADDPAD_005RT_A3 * (double)x * x * x +
                    CY101_3P4V_YULONG_ADDPAD_005RT_A4 * (double)x * x * x * x +
                    CY101_3P4V_YULONG_ADDPAD_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Qingning CY101 at 3.4 V (005RT). */
#define CY101_3P4V_QINGNING_005RT_A0                158658.60129549567
#define CY101_3P4V_QINGNING_005RT_A1                -20.890450552413718
#define CY101_3P4V_QINGNING_005RT_A2                0.0011231996265119839
#define CY101_3P4V_QINGNING_005RT_A3                -3.0077587724258927e-08
#define CY101_3P4V_QINGNING_005RT_A4                4.0067727703825846e-13
#define CY101_3P4V_QINGNING_005RT_A5                -2.130990260564795e-18

ANALOG_TRAVEL_FAST(cy101_3p4v_curve_polynomial_qingning_005RT)
uint16_t cy101_3p4v_curve_polynomial_qingning_005RT(uint16_t x)
{
    double result = CY101_3P4V_QINGNING_005RT_A0 + CY101_3P4V_QINGNING_005RT_A1 * (double)x +
                    CY101_3P4V_QINGNING_005RT_A2 * (double)x * x + CY101_3P4V_QINGNING_005RT_A3 * (double)x * x * x +
                    CY101_3P4V_QINGNING_005RT_A4 * (double)x * x * x * x +
                    CY101_3P4V_QINGNING_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}
/* Ciyu CY101 at 3.4 V (005RT). */
#if defined(ANALOG_TRAVEL_LEGACY_35SW)
#define CY101_3P4V_CIYU_005RT_A0 CY101_3P4V_CIYU_ADDPAD_005RT_A0
#define CY101_3P4V_CIYU_005RT_A1 CY101_3P4V_CIYU_ADDPAD_005RT_A1
#define CY101_3P4V_CIYU_005RT_A2 CY101_3P4V_CIYU_ADDPAD_005RT_A2
#define CY101_3P4V_CIYU_005RT_A3 CY101_3P4V_CIYU_ADDPAD_005RT_A3
#define CY101_3P4V_CIYU_005RT_A4 CY101_3P4V_CIYU_ADDPAD_005RT_A4
#define CY101_3P4V_CIYU_005RT_A5 CY101_3P4V_CIYU_ADDPAD_005RT_A5
#else
#define CY101_3P4V_CIYU_005RT_A0                126257.25399561167
#define CY101_3P4V_CIYU_005RT_A1                -16.739542999129544
#define CY101_3P4V_CIYU_005RT_A2                0.0009128740594014944
#define CY101_3P4V_CIYU_005RT_A3                -2.48453358596442e-08
#define CY101_3P4V_CIYU_005RT_A4                3.3708726170110015e-13
#define CY101_3P4V_CIYU_005RT_A5                -1.832223896320167e-18
#endif

ANALOG_TRAVEL_FAST(cy101_3p4v_curve_polynomial_ciyu_005RT)
uint16_t cy101_3p4v_curve_polynomial_ciyu_005RT(uint16_t x)
{
    double result = CY101_3P4V_CIYU_005RT_A0 + CY101_3P4V_CIYU_005RT_A1 * (double)x +
                    CY101_3P4V_CIYU_005RT_A2 * (double)x * x + CY101_3P4V_CIYU_005RT_A3 * (double)x * x * x +
                    CY101_3P4V_CIYU_005RT_A4 * (double)x * x * x * x +
                    CY101_3P4V_CIYU_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* Lanbing CY101 at 3.4 V with two spacers (005RT). */
#define CY101_3P4V_LANBING_005RT_A0                187540.51106168577
#define CY101_3P4V_LANBING_005RT_A1                -24.563789441639546
#define CY101_3P4V_LANBING_005RT_A2                0.0013119929635693618
#define CY101_3P4V_LANBING_005RT_A3                -3.4991009256082794e-08
#define CY101_3P4V_LANBING_005RT_A4                4.655573684397795e-13
#define CY101_3P4V_LANBING_005RT_A5                -2.4801392363256483e-18

ANALOG_TRAVEL_FAST(cy101_3p4v_curve_polynomial_lanbing_005RT)
uint16_t cy101_3p4v_curve_polynomial_lanbing_005RT(uint16_t x)
{
    double result = CY101_3P4V_LANBING_005RT_A0 + CY101_3P4V_LANBING_005RT_A1 * (double)x +
                    CY101_3P4V_LANBING_005RT_A2 * (double)x * x + CY101_3P4V_LANBING_005RT_A3 * (double)x * x * x +
                    CY101_3P4V_LANBING_005RT_A4 * (double)x * x * x * x +
                    CY101_3P4V_LANBING_005RT_A5 * (double)x * x * x * x * x;
    result = result * 5;

    if (result > UINT16_MAX) {
        return UINT16_MAX;
    }
    if (result < 0) {
        return 0;
    }

    return (uint16_t)result;
}

/* The 35sw names use the same coefficients as the spacer curves. */
uint16_t cy101_3p4v_curve_polynomial_xingtong_005RT(uint16_t x)
    __attribute__((alias("cy101_3p4v_curve_polynomial_xingtong_addpad_005RT")));
uint16_t cy101_3p4v_curve_polynomial_wanciwang_005RT(uint16_t x)
    __attribute__((alias("cy101_3p4v_curve_polynomial_wanciwang_addpad_005RT")));
uint16_t cy101_3p4v_curve_polynomial_yulong_005RT(uint16_t x)
    __attribute__((alias("cy101_3p4v_curve_polynomial_yulong_addpad_005RT")));

/* Normalize a key's calibrated ADC range to the reference curve input. */
ANALOG_TRAVEL_FAST(map_value)
uint16_t map_value(uint16_t x, uint16_t x_full_new, uint16_t x_zero_new, uint16_t x_full_ref, uint16_t x_zero_ref)
{
    return (float)(x - x_full_new) * (x_zero_ref - x_full_ref) / (x_zero_new - x_full_new) + x_full_ref;
}

/* Convert a calibrated ADC sample into bounded key travel. */
ANALOG_TRAVEL_FAST(convert_to_travel)
uint16_t convert_to_travel(uint8_t index, uint8_t row, uint8_t col, uint16_t value, calibrated_value_t *cal_val)
{
    int16_t travel = 0;
    uint16_t traval_full_default_val = 0;
    uint16_t x;
    calibrated_value_t *p_calib = cal_val;

    if (value > p_calib->zero_travel) {
        value = p_calib->zero_travel;
    }
    if (value < p_calib->full_travel) {
        value = p_calib->full_travel;
    }
    if ((row == top_dead_key.row_idx) && (col == top_dead_key.col_idx)) {
        x = map_value(value, p_calib->full_travel, p_calib->zero_travel - top_dead_key.dead_val,
                      switch_dat[index].curve_data.ref_full_val, switch_dat[index].curve_data.ref_zero_val);
    } else {
        x = map_value(value, p_calib->full_travel, p_calib->zero_travel, switch_dat[index].curve_data.ref_full_val,
                      switch_dat[index].curve_data.ref_zero_val);
    }

    if (x > switch_dat[index].curve_data.ref_zero_val) {
        x = switch_dat[index].curve_data.ref_zero_val;
    }
    travel = (uint16_t)(switch_dat[index].curve_data.polynomial(x) + 0.5) - traval_zero_init_val;
    if (travel < 0) {
        travel = 0;
    }
    traval_full_default_val = traval_full_init_val - traval_zero_init_val;

    if (travel >= (traval_full_default_val - (TRAVEL_SCALE * switch_dat[index].curve_data.btm_dead_travel))) {
        travel = traval_full_default_val - (TRAVEL_SCALE * switch_dat[index].curve_data.btm_dead_travel);
    }

    return (uint16_t)travel & 0xFFFF;
}

/* Cache the selected curve endpoints for subsequent travel conversions. */
ANALOG_TRAVEL_FAST(analog_traval_init)
void analog_traval_init(uint8_t index, uint16_t *zero_val, uint16_t *full_val, switch_param_t *sw_dat)
{
    switch_dat = sw_dat;
    *zero_val = traval_zero_init_val =
        (switch_dat[index].curve_data.polynomial(switch_dat[index].curve_data.ref_zero_val) + 0.5);
    *full_val = traval_full_init_val =
        (switch_dat[index].curve_data.polynomial(switch_dat[index].curve_data.ref_full_val) + 0.5);
}

/* Calculate the span from the reference zero point to the measured endpoint. */
ANALOG_TRAVEL_FAST(full_travel_calc)
float full_travel_calc(uint16_t full_val, uint8_t index)
{
    return (double)(switch_dat[index].curve_data.polynomial(full_val) -
                    switch_dat[index].curve_data.polynomial(switch_dat[index].curve_data.ref_zero_val));
}