/************************************************************
 * <bsn.cl fy=2014 v=onl>
 *
 *           Copyright 2014 Big Switch Networks, Inc.
 *           Copyright 2014 Accton Technology Corporation.
 *
 * Licensed under the Eclipse Public License, Version 1.0 (the
 * "License"); you may not use this file except in compliance
 * with the License. You may obtain a copy of the License at
 *
 *        http://www.eclipse.org/legal/epl-v10.html
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND,
 * either express or implied. See the License for the specific
 * language governing permissions and limitations under the
 * License.
 *
 * </bsn.cl>
 ************************************************************
 *
 * Thermal Sensor Platform Implementation.
 *
 ***********************************************************/
#include <onlplib/file.h>
#include <onlp/platformi/thermali.h>
#include "platform_lib.h"

#define PSU1_MODEL_NAME_PATH "/sys/devices/platform/as7535_28xb_psu/psu1_model"
#define PSU2_MODEL_NAME_PATH "/sys/devices/platform/as7535_28xb_psu/psu2_model"
#define VALIDATE(_id)                           \
    do {                                        \
        if(!ONLP_OID_IS_THERMAL(_id)) {         \
            return ONLP_STATUS_E_INVALID;       \
        }                                       \
    } while(0)

static char* devfiles__[] = { /* must map with onlp_thermal_id */
    NULL,
    NULL,                  /* CPU_CORE files */
    "/sys/devices/platform/as7535_28xb_thermal/temp1_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp2_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp3_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp4_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp5_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp6_input",
    "/sys/devices/platform/as7535_28xb_psu/psu1_temp1_input",
    "/sys/devices/platform/as7535_28xb_psu/psu1_temp2_input",
    "/sys/devices/platform/as7535_28xb_psu/psu1_temp3_input",
    "/sys/devices/platform/as7535_28xb_psu/psu2_temp1_input",
    "/sys/devices/platform/as7535_28xb_psu/psu2_temp2_input",
    "/sys/devices/platform/as7535_28xb_psu/psu2_temp3_input",
};

static char* devfiles_r02__[] = { /* must map with onlp_thermal_id */
    NULL,
    NULL,                  /* CPU_CORE files */
    "/sys/devices/platform/as7535_28xb_thermal/temp1_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp2_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp3_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp4_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp5_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp6_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp7_input",
    "/sys/devices/platform/as7535_28xb_thermal/temp8_input",
    "/sys/devices/platform/as7535_28xb_psu/psu1_temp1_input",
    "/sys/devices/platform/as7535_28xb_psu/psu1_temp2_input",
    "/sys/devices/platform/as7535_28xb_psu/psu1_temp3_input",
    "/sys/devices/platform/as7535_28xb_psu/psu2_temp1_input",
    "/sys/devices/platform/as7535_28xb_psu/psu2_temp2_input",
    "/sys/devices/platform/as7535_28xb_psu/psu2_temp3_input",
};


static char* cpu_coretemp_files[] = {
    "/sys/devices/platform/coretemp.0*temp2_input",
    "/sys/devices/platform/coretemp.0*temp3_input",
    "/sys/devices/platform/coretemp.0*temp4_input",
    "/sys/devices/platform/coretemp.0*temp5_input",
    "/sys/devices/platform/coretemp.0*temp6_input",
    "/sys/devices/platform/coretemp.0*temp7_input",
    "/sys/devices/platform/coretemp.0*temp8_input",
    "/sys/devices/platform/coretemp.0*temp9_input",
    NULL,
};

/* Static values */
static onlp_thermal_info_t tinfo[] = {
    { }, /* Not used */
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_CPU_CORE), "CPU Core", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {94000, 100000, 103000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_1_ON_MAIN_BROAD), "LM75-4B", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {74000, 79000, 84000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_2_ON_MAIN_BROAD), "TMP431_0x4C_U50", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {84000, 89000, 94000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_3_ON_MAIN_BROAD), "TMP431_0x4C_MAC", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {97000, 102000, 107000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_4_ON_MAIN_BROAD), "LM75-4D", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {87000, 92000, 97000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_5_ON_MAIN_BROAD), "LM75-4E", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {80000, 85000, 90000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_6_ON_MAIN_BROAD), "LM75-4F", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {80000, 85000, 90000}
    },
    { }, /*psu1 temp1*/
    { }, /*psu1 temp2*/
    { }, /*psu1 temp3*/
    { }, /*psu2 temp1*/
    { }, /*psu2 temp2*/
    { }  /*psu2 temp3*/
};

/* Static values for R02*/
static onlp_thermal_info_t tinfo_r02[] = {
    { }, /* Not used */
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_CPU_CORE), "CPU Core", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {94000, 100000, 103000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_1_ON_MAIN_BROAD), "LM75-4B", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {74000, 79000, 84000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_2_ON_MAIN_BROAD), "TMP431_0x4C_U50", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {84000, 89000, 94000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_3_ON_MAIN_BROAD), "TMP431_0x4C_MAC", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {97000, 102000, 107000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_4_ON_MAIN_BROAD), "LM75-4D", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {87000, 92000, 97000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_5_ON_MAIN_BROAD), "LM75-4E", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {80000, 85000, 90000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_6_ON_MAIN_BROAD), "LM75-4F", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {80000, 85000, 90000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_7_ON_MAIN_BROAD), "TMP431_0x4C_U93", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {82000, 87000, 92000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_8_ON_MAIN_BROAD), "TMP431_0x4C_C10", 0, {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {102000, 107000, 112000}
    },
    { }, /*psu1 temp1*/
    { }, /*psu1 temp2*/
    { }, /*psu1 temp3*/
    { }, /*psu2 temp1*/
    { }, /*psu2 temp2*/
    { }  /*psu2 temp3*/
};

/* Static values for PSU1 model : PS-2601-6R*/
static onlp_thermal_info_t tinfo_psu1_model_1[] = {
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_1_ON_PSU1), "PSU-1 Thermal Sensor 1", ONLP_PSU_ID_CREATE(PSU1_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {85000, 90000, 95000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_2_ON_PSU1), "PSU-1 Thermal Sensor 2", ONLP_PSU_ID_CREATE(PSU1_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {110000, 115000, 120000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_3_ON_PSU1), "PSU-1 Thermal Sensor 3", ONLP_PSU_ID_CREATE(PSU1_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {95000, 100000, 105000}
    }
};

/* Static values for PSU1 model : DD-2601-6R*/
static onlp_thermal_info_t tinfo_psu1_model_2[] = {
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_1_ON_PSU1), "PSU-1 Thermal Sensor 1", ONLP_PSU_ID_CREATE(PSU1_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {80000, 103000, 105000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_2_ON_PSU1), "PSU-1 Thermal Sensor 2", ONLP_PSU_ID_CREATE(PSU1_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {82500, 105500, 107500}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_3_ON_PSU1), "PSU-1 Thermal Sensor 3", ONLP_PSU_ID_CREATE(PSU1_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {85000, 108000, 110000}
    }
};

/* Static values for PSU2 model : PS-2601-6R*/
static onlp_thermal_info_t tinfo_psu2_model_1[] = {
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_1_ON_PSU2), "PSU-2 Thermal Sensor 1", ONLP_PSU_ID_CREATE(PSU2_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {85000, 90000, 95000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_2_ON_PSU2), "PSU-2 Thermal Sensor 2", ONLP_PSU_ID_CREATE(PSU2_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {110000, 115000, 120000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_3_ON_PSU2), "PSU-2 Thermal Sensor 3", ONLP_PSU_ID_CREATE(PSU2_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {95000, 100000, 105000}
    }
};

/* Static values for PSU2 model : DD-2601-6R*/
static onlp_thermal_info_t tinfo_psu2_model_2[] = {
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_1_ON_PSU2), "PSU-2 Thermal Sensor 1", ONLP_PSU_ID_CREATE(PSU2_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {80000, 103000, 105000}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_2_ON_PSU2), "PSU-2 Thermal Sensor 2", ONLP_PSU_ID_CREATE(PSU2_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {82500, 105500, 107500}
    },
    {   { ONLP_THERMAL_ID_CREATE(THERMAL_3_ON_PSU2), "PSU-2 Thermal Sensor 3", ONLP_PSU_ID_CREATE(PSU2_ID), {0} },
        ONLP_THERMAL_STATUS_PRESENT,
        ONLP_THERMAL_CAPS_ALL, 0, {85000, 108000, 110000}
    }
};

/*
 * This will be called to intiialize the thermali subsystem.
 */
int
onlp_thermali_init(void)
{
    return ONLP_STATUS_OK;
}

/*
 * Retrieve the information structure for the given thermal OID.
 *
 * If the OID is invalid, return ONLP_E_STATUS_INVALID.
 * If an unexpected error occurs, return ONLP_E_STATUS_INTERNAL.
 * Otherwise, return ONLP_STATUS_OK with the OID's information.
 *
 * Note -- it is expected that you fill out the information
 * structure even if the sensor described by the OID is not present.
 */
int
onlp_thermali_info_get(onlp_oid_t id, onlp_thermal_info_t* info)
{
    int tid;
    VALIDATE(id);
    int pcb_id = 0;

    char *psu1_module = NULL;
    char *psu2_module = NULL;
    onlp_thermal_info_t psu_info[PSU_ALL_TEMP_NUM] = {};

    onlp_file_read_str(&psu1_module, PSU1_MODEL_NAME_PATH);
    onlp_file_read_str(&psu2_module, PSU2_MODEL_NAME_PATH);

    if(strcmp(psu1_module, "PS-2601-6R") == 0) {
        memcpy(psu_info, tinfo_psu1_model_1, sizeof(tinfo_psu1_model_1));
    } else { /*DD-2601-6R*/
        memcpy(psu_info, tinfo_psu1_model_2, sizeof(tinfo_psu1_model_2));
    }

    if(strcmp(psu2_module, "PS-2601-6R") == 0) {
        memcpy(psu_info + PSU1_TEMP_NUM, tinfo_psu2_model_1, sizeof(tinfo_psu2_model_1));
    } else { /*DD-2601-6R*/
        memcpy(psu_info + PSU1_TEMP_NUM, tinfo_psu2_model_2, sizeof(tinfo_psu2_model_2));
    }

    tid = ONLP_OID_ID_GET(id);

    pcb_id = get_pcb_id();

    if (pcb_id == 1) {
        memcpy(&tinfo_r02[CHASSIS_THERMAL_COUNT_R02 + 1], psu_info, PSU_ALL_TEMP_NUM * sizeof(onlp_thermal_info_t));
        *info = tinfo_r02[tid];
    }
    else {
        memcpy(&tinfo[CHASSIS_THERMAL_COUNT + 1], psu_info, PSU_ALL_TEMP_NUM * sizeof(onlp_thermal_info_t));
        *info = tinfo[tid];
    }

    if (tid == THERMAL_CPU_CORE) {
        return onlp_file_read_int_max(&info->mcelsius, cpu_coretemp_files);
    }

    AIM_FREE_IF_PTR(psu1_module);
    AIM_FREE_IF_PTR(psu2_module);

    if (pcb_id == 1)
        return onlp_file_read_int(&info->mcelsius, devfiles_r02__[tid]);

    return onlp_file_read_int(&info->mcelsius, devfiles__[tid]);
}
