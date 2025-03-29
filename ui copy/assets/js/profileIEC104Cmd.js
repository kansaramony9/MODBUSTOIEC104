/* Modbus mapped with IEC104 command */
let MODBUS_CMD_MAPPED_DATA = null,
    PREV_SELECTED_CMD_ASDU = null

/**
 * Gets unmapped device list from IEC104 command and pass it to callback function
 * @param {*} callbackFun
 */
function getUnmappedDeviceListCmd(callbackFun) {
    $.ajax({
        type: 'post',
        data: {
            getCmdUnmappedList: '1',
        },
        success: function (result) {
            // console.log(result)
            result = JSON.parse(result) //converting to array
            callbackFun(result)
        },
    })
}
/**
 * Show/Hides digital input device for ASDU type Double point for given formId
 * @param {String} formId formId for which changes to be done
 * @param {Array} result list of all unmapped digital input
 * @param {*} deviceName name of digital input to remove from showing
 */
function updateSecondDODropdown(formId, result, deviceName = '') {
    const doubleTypeInputID = formId.includes('add')
        ? 'objdoubleTypeCmd'
        : 'edoubleTypeCmd'

    selectOption = new Option('Select', '', true, false)
    $('#' + doubleTypeInputID).empty() //clearing previous device list

    $('#' + doubleTypeInputID)
        .append(selectOption)
        .trigger('change')

    result.forEach(function (value, index, array) {
        newOption = new Option(value, value, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user

        /* If device is digital input and that is not to be hidden */
        if (value.toString().includes('DO') && value.toString() != deviceName) {
            $('#' + doubleTypeInputID)
                .append(newOption)
                .trigger('change')
        }
    })
}

function getRowIdCmdMappedList(rowid, callback = null) {
    $.ajax({
        type: 'post',
        data: {
            getModbusAddrCmdMapList: rowid,
        },
        success: function (result) {
            result = JSON.parse(result) //converting to array
            // console.log(result)
            if (callback) {
                callback(result)
            }
        },
    })
}

/**
 * Setting mapping form input properties to default settings.
 * @param {*} formId
 */
function setMapDefaultInputPropertiesCmd(formId) {
    const doublePointRowId = formId.includes('add')
        ? 'digitalOutput2SelectRow'
        : 'edigitalOutput2SelectRow'

    const doublePointSelectId = formId.includes('add')
        ? 'objdoubleTypeCmd'
        : 'edoubleTypeCmd'

    const modbusP1RowId = 'modbusp1Row'

    const modbusP1Id = 'modbusp1Cmd'

    const modbusP2RowId = 'modbusp2Row'

    const modbusP2Id = 'modbusp2Cmd'

    const shortPulseId = formId.includes('add')
        ? 'objshortpulseCmd'
        : 'eshortpulseCmd'

    const longPulseID = formId.includes('add')
        ? 'objlongpulseCmd'
        : 'elongpulseCmd'

    /* Removing  required attribute from modbus parameter 1 default*/
    $(`#${doublePointSelectId}`).attr('required', false)

    /* Hiding Double Point Dropdown Row default */
    $(`#${doublePointRowId}`).hide()

    /* Removing  required attribute from modbus parameter 1 default*/
    $(`#${formId} #${modbusP1Id}`).attr('required', false)

    /* Hiding Modbus Parameter 1 input row default*/
    $(`#${formId} #${modbusP1RowId}`).hide()

    /* Removing  required attribute from modbus parameter 2 default*/
    $(`#${formId} #${modbusP2Id}`).attr('required', false)

    /* Hiding Modbus Parameter 2 input row default*/
    $(`#${formId} #${modbusP2RowId}`).hide()

    /*  Setting  Short pulse in ms as default */
    $('#' + shortPulseId).val(3000)

    /*  Setting  Long pulse in ms as default */
    $('#' + longPulseID).val(5000)
}
/**
 * Sets default slave type for modbus or digital output as
 * per available device count. If device count is 1 for modbus/DO then it will
 * hide double command else it will show and set default value in modbus P1
 * input box in case of selected device is modbus
 * @param {*} formId
 */
function setSlaveTypesForCmd(formId) {
    const selectedDevice = getSelected104SlaveDeviceCmd(formId)
    let remainingPoints = -1
    const slaveDeviceSelectId = formId.includes('add')
        ? 'objslavedeviceCmd'
        : 'eslavedeviceCmd'

    const doublePointSelectId = formId.includes('add')
        ? 'objdoubleTypeCmd'
        : 'edoubleTypeCmd'

    const modbusP1Id = 'modbusp1Cmd'

    if (selectedDevice.includes('DO-')) {
        /* Getting available  Digital Output count to show/hide double command */
        remainingPoints = $(`#${doublePointSelectId} option`).length - 1
        console.log(`Total Digital Outputs are : ${remainingPoints}`)
    } else {
        const modbusData = getModbusPointsByRowId('example1', 0, selectedDevice)

        /* Getting first available Modbus address in squenceto set in modbus p1 and selected modbus string's available count to show/hide double command */

        let [lastModbusAddr, remainingModbusPoints] =
            getModbusLastAddressAndRemainingPointsCmd(formId)

        remainingPoints = remainingModbusPoints

        $(`#${formId} #${modbusP1Id}`).val(lastModbusAddr + 1)

        console.log(`Total modbus points are ${remainingPoints}`)
    }

    toggleDoubleCommandType(formId, remainingPoints == 1)
}

function changeMapModalInputPropertiesCmd(
    slaveType,
    deviceName,
    formId,
    modbusData = null
) {
    let stype = +slaveType

    const descriptionId = formId.includes('add')
        ? 'objslavedescCmd'
        : 'eslavedescCmd'

    const isDoubleCommand = stype == 22 || stype == 23 ? true : false

    const doublePointSelectId = formId.includes('add')
        ? 'objdoubleTypeCmd'
        : 'edoubleTypeCmd'

    const modbusP1Id = 'modbusp1Cmd'
    const modbusP2Id = 'modbusp2Cmd'

    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetypeCmd'
        : 'eslavetypeCmd'

    setMapDefaultInputPropertiesCmd(formId)

    if (modbusData !== null) {
        /* Showing modbus P1 and P2 Address and setting required true */

        /* Setting modbus description */
        $(`#${descriptionId}`).val(modbusData[3])

        /* Setting Modbus Points as data attribute for modbus p1 input element */
        $(`#${formId} #${modbusP1Id}`).attr('data-modbus-points', modbusData[6])

        /* Setting Modbus Points as data attribute for modbus p2 input element */
        $(`#${formId} #${modbusP2Id}`).attr('data-modbus-points', modbusData[6])
    } else if (deviceName.includes('DO-')) {
        /* For digital out device */
        let doNo = deviceName.split('-')[1].trim()

        let description = null
        description = deviceName.includes('DO-') ? `Digital Output ${doNo}` : ``

        if (isDoubleCommand) {
            let secondDeviceNo = $(`#${doublePointSelectId}`)
                .val()
                .split('-')[1]
            description = `${description} | Digital Output ${secondDeviceNo}`
        }

        /* Setting Digital Output description */
        $(`#${descriptionId}`).val(description)
    }

    if (deviceName.includes('DO')) {
        /**
         * If device name is Digital Out then set Single Command as default
         * ASDU type and trigger on change event for that select
         **/

        $(`#${slaveTypeSelectId}`).val(20).trigger('change')
    }

    setSlaveTypesForCmd(formId)
}

/**
 * Changes form input properties for given rowid
 * @param {*} slaveType ASDU Type no
 * @param {*} deviceName name of device as per which input properties will be changed
 * @param {*} formId
 * @param {*} modbusData modbus data for given device if it not Analog/Digital Input
 */
function update104SlaveTypesListCmd(
    slaveType,
    deviceName,
    formId,
    modbusData = null
) {
    /* If Modbus or Analog Input */
    if (!deviceName.includes('DO-')) {
        /* Modbus Parameter 1 input min & max attribute set */
        $(`#${formId} #modbusp1Cmd`).attr({
            min: +modbusData[5] + 1,
            max:
                modbusData[4].includes('32') || modbusData[4].includes('Float')
                    ? +modbusData[5] + 2 * +modbusData[6]
                    : +modbusData[5] + +modbusData[6],
        })

        /* Modbus Parameter 2 input min & max attribute set */
        $(`#${formId} #modbusp2Cmd`).attr({
            min: +modbusData[5] + 1,
            max:
                modbusData[4].includes('32') || modbusData[4].includes('Float')
                    ? +modbusData[5] + 2 * +modbusData[6]
                    : +modbusData[5] + +modbusData[6],
        })

        //if Read Coil / Discrete Input
        if (!modbusData[2].toLowerCase().includes('register')) {
            deviceName = 'DO'
        } else {
            //if Read Holding / Input Register
            // deviceName = 'AO'
        }
    } else {
        getUnmappedDeviceListCmd(result => {
            updateSecondDODropdown(formId, result, deviceName)
        })
    }

    /* For toggling ASDU Slave type between Single/Double and Measured Values*/
    //    showIEC104ObjectTypes(slaveType, deviceName, formId)

    /* Changing input property */
    changeMapModalInputPropertiesCmd(slaveType, deviceName, formId, modbusData)
}

/**
 * Sets Map Details from "res" Object into input edit modal for updating.
 * @param {Object} res
 */
function setCmdEditModalMapData(res) {
    const formId = 'editCmdMapModalForm'
    let modbusData = null
    const slaveDevice = res['device']
    const slaveType = +res['slave_type']

    PREV_SELECTED_CMD_ASDU = -1

    showIEC104ObjectTypesCmd(res, formId)

    $('#eslavedescCmd').val(res['description'])
    $('#eslavetypeCmd').val(res['slave_type']).trigger('change')

    if (!slaveDevice.includes('DO-')) {
        /* If selected device id modbus */

        $(`#${formId} #modbusp1Cmd`).val(+res['operate_p1'] + 1)

        if (slaveType === 22 || slaveType === 23) {
            /* If double command then set second modbus point*/
            $(`#${formId} #modbusp2Cmd`).val(+res['operate_p2'] + 1)
        }
    } else {
        /* If selected device id digital output */
    }
    console.log(res['select_before_execute'])

    $('#eobjaddCmd').val(res['object_address'])
    $('#eCommonASDUCmd').val(res['common_asdu'])
    $('#eshortpulseCmd').val(res['short_pulse'])
    $('#euelongpulseCmdpper').val(res['long_pulse'])
    $('#eselectexecuteCmd').val(`${res['select_before_execute']}`)
}

/**
 * Gets mapping details of command for given mapid when clicked on Edit button.
 * Also sets all input properties as per data
 * @param {*} mapid Edit Modal requested map id
 */
function getCmdMapDetails(mapid) {
    const formId = 'editCmdMapModalForm'
    let modbusData = null

    $('#mapid_cmd').val(mapid)

    /* Getting command mapping data */
    $.ajax({
        // url: 'editmap.php?mapid=' + mapid,
        type: 'post',
        dataType: 'json',
        data: { getCmdMappingDetails: mapid },
        success: function (result) {
            console.log(result)
            ip1 = result['map_str']
            const stypee = +ip1['slave_type']
            const devicee = ip1['device']

            /* If mapped_iec104_addr_list is array and not 0 */
            if (
                Array.isArray(result['mapped_iec104_addr_list']) &&
                result['mapped_iec104_addr_list'].length != 0
            ) {
                OBJECT_ADDRESS_LIST = result['mapped_iec104_addr_list']
            } else {
                OBJECT_ADDRESS_LIST = null
            }

            if (
                Array.isArray(result['modbus_mapped_list']) &&
                result['modbus_mapped_list'].length != 0
            ) {
                MODBUS_CMD_MAPPED_DATA = result['modbus_mapped_list']
            } else {
                MODBUS_CMD_MAPPED_DATA = null
            }

            /**
             *Changing object address input value and data attribute
             *with last object address inserted incrementing by 1.
             *If not found then default object address will be 3000
             */
            $(`#${formId} #eobjaddCmd`).val(
                OBJECT_ADDRESS_LIST
                    ? OBJECT_ADDRESS_LIST[OBJECT_ADDRESS_LIST.length - 1] + 1
                    : 3000
            )
            $(`#${formId} #eobjaddCmd`).attr(
                'data-object-address',
                OBJECT_ADDRESS_LIST
                    ? OBJECT_ADDRESS_LIST[OBJECT_ADDRESS_LIST.length - 1] + 1
                    : 3000
            )

            /* Getting modbus data from table */
            if (!devicee.includes('DO-')) {
                modbusData = getModbusPointsByRowId(
                    'example1',
                    0,
                    devicee.split('-')[0]
                )
            }

            $('#eslavedeviceCmd').val(ip1['device'])

            /* Changing input properties as per modbus data*/
            update104SlaveTypesListCmd(stypee, devicee, formId, modbusData)

            /* Setting mapping details to edit modal */
            setCmdEditModalMapData(ip1)
        },
    })
}

$(function () {
    /* IEC104 Command Add Map button on click event handler */
    $('#addCmdMapButton').on('click', function () {
        const formId = 'addCmdMapModal'

        getObjectAddressList(addrList => {
            OBJECT_ADDRESS_LIST = addrList
            if (addrList.length == 0) {
                OBJECT_ADDRESS_LIST = null
            }

            /**
             *Changing object address input value and data attribute
             *with last object address inserted incrementing by 1.
             *If not found then default object address will be 3000
             */
            $(`#${formId} #objaddCmd`).val(
                addrList.length ? addrList[addrList.length - 1] + 1 : 3000
            )
        })

        getUnmappedDeviceListCmd(result => {
            $('#objslavedeviceCmd').empty() //clearing previous device list

            let selectOption = new Option('Select', '', true, false)
            $('#objslavedeviceCmd').append(selectOption)

            //adding updated unmapped list
            result.forEach(function (value, index, array) {
                const opttxt = value

                const optVal = value.toLowerCase().includes('do-')
                    ? value
                    : value.split('-')[0]

                // const optVal = value.split('-')[0] //original here option value will contain only 'AI' or 'DI' instead of 'AI-1' or 'DI-2'
                newOption = new Option(opttxt, optVal, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user
                $('#objslavedeviceCmd').append(newOption)
            })

            updateSecondDODropdown(formId, result)
        })
    })

    //on slave device change of command for add map
    $('#objslavedeviceCmd').on('change', function () {
        /* Clearing Previously selected slave type as new device is changed */
        PREV_SELECTED_CMD_ASDU = -1

        const add_deviceName = this.value
        const formId = $(this).closest('form').attr('id')
        let modbus_Data = null
        let stype = ''
        if (!add_deviceName.includes('DO-')) {
            /* Modbus */
            getRowIdCmdMappedList(add_deviceName, result => {
                /* Setting selected modbus Device IEC104 Command Mapped list */
                if (Array.isArray(result) && result.length != 0) {
                    MODBUS_CMD_MAPPED_DATA = result
                } else {
                    MODBUS_CMD_MAPPED_DATA = null
                }

                modbusData = getModbusPointsByRowId(
                    'example1',
                    0,
                    add_deviceName.split('-')[0]
                )

                update104SlaveTypesListCmd(
                    stype,
                    add_deviceName,
                    formId,
                    modbusData
                )
            })
        } else {
            /* Digital Output */
            update104SlaveTypesListCmd(stype, add_deviceName, formId)
        }
    })

    /* On Slave Type change i.e. Single command, Double command,etc event handler */
    $('#objslavetypeCmd,#eslavetypeCmd').on('change', function () {
        let pointNo1 = ''
        const formId = $(this).closest('form').attr('id')
        const slaveType = this.value
        const descriptionId = formId.includes('add')
            ? 'objslavedescCmd'
            : 'eslavedescCmd'

        const doublePointRowId = formId.includes('add')
            ? 'digitalOutput2SelectRow'
            : 'edigitalOutput2SelectRow'

        const doublePointSelectId = formId.includes('add')
            ? 'objdoubleTypeCmd'
            : 'edoubleTypeCmd'

        const modbusP1RowId = 'modbusp1Row'

        const modbusP1Id = 'modbusp1Cmd'

        const modbusP2RowId = 'modbusp2Row'

        const modbusP2Id = 'modbusp2Cmd'

        const selectedDevice = getSelected104SlaveDeviceCmd(formId)

        /* If selected device is empty or null then return */
        if (selectedDevice === null || !selectedDevice) {
            return
        }

        if (selectedDevice.includes('DO-')) {
            pointNo1 = selectedDevice.split('-')[1]
        }
        if (
            (PREV_SELECTED_CMD_ASDU == 20 || PREV_SELECTED_CMD_ASDU == 21) &&
            (+slaveType == 20 || +slaveType == 21)
        ) {
            /* Single Command */

            return
        } else if (
            (PREV_SELECTED_CMD_ASDU == 22 || PREV_SELECTED_CMD_ASDU == 23) &&
            (+slaveType == 22 || +slaveType == 23)
        ) {
            /* Double Command */
            return
        }

        /* Clearing Modbus P2 value as Slave type is changed */
        $(`#${modbusP2Id}`).val('')

        PREV_SELECTED_CMD_ASDU = +slaveType

        /* Disabling all parameters for Double Command despite of selected device is Modbus/Digital Out default*/

        /* Hiding Double Point Dropdown Row  */
        $(`#${doublePointRowId}`).hide()

        /* Removing  required attribute from Digital Out double point */
        $(`#${doublePointSelectId}`).attr('required', false)

        /* Removing  required attribute from modbus parameter 2 */
        $(`#${formId} #${modbusP2Id}`).attr('required', false)

        /* Resetting modbus p2 value */
        $(`#${formId} #${modbusP2Id}`).val('')

        /* Hiding Modbus Parameter 2 input row */
        $(`#${formId} #${modbusP2RowId}`).hide()

        if (selectedDevice.includes('DO-')) {
            /* For Digital Output */

            /* For edit Command for Digital Out no changes are allowed for DO pins */
            if (!formId.includes('edit')) {
                /* If slave type is Double Command then only show double point selection */
                if (slaveType == 22 || slaveType == 23) {
                    /* Showing Double Point Dropdown Row  */
                    $(`#${doublePointRowId}`).show()

                    /* Setting  required attribute for Digital Out double point */
                    $(`#${doublePointSelectId}`).attr('required', true)
                } else {
                    $(`#${descriptionId}`).val(`Digital Output ${pointNo1}`)
                }
            }

            /* Removing  required attribute from modbus parameter 1 */
            $(`#${formId} #${modbusP1Id}`).attr('required', false)

            /* Hiding Modbus Parameter 1 input row */
            $(`#${formId} #${modbusP1RowId}`).hide()
        } else {
            /* For Modbus */

            /* Showing Modbus Parameter 1 input row */
            $(`#${formId} #${modbusP1RowId}`).show()

            /* Setting  required attribute for modbus parameter 1 */
            $(`#${formId} #${modbusP1Id}`).attr('required', true)

            /* If slave type is double command then only show modbus second parameter for double point */
            if (slaveType == 22 || slaveType == 23) {
                /* Showing Modbus Parameter 2 input row */
                $(`#${formId} #${modbusP2RowId}`).show()

                /* Setting  required attribute for modbus parameter 2 */
                $(`#${formId} #${modbusP2Id}`).attr('required', true)
            }
        }
    })

    /**
     *  Double type on change event
     * */
    $('#objdoubleTypeCmd,#edoubleTypeCmd').on('change', function (e) {
        const do2Point = $(this).val()
        const formId = $(this).closest('form').prop('id')
        const do1Point = getSelected104SlaveDeviceCmd(formId)
        const descriptionId = formId.includes('add')
            ? 'objslavedescCmd'
            : 'eslavedescCmd'

        if (!do2Point) {
            return
        }

        const pointNo1 = do1Point.split('-')[1]
        const pointNo2 = do2Point.split('-')[1]
        $(`#${descriptionId}`).val(
            ` Digital Output ${pointNo1} | Digital Output ${pointNo2}`
        )
    })

    /**
     * On starting object address textbox leave event.
     * Checks object address inserted is valid or not.
     * Replaces with new object address if not valid.
     * This event will only trigger when address type is structured
     **/
    $('#objaddCmd,#eobjaddCmd').on('focusout', function (e) {
        console.log('Object Address Input Textbox Left')
        const ele = e.target
        const formId = $(ele).closest('form').attr('id')
        const checkObjAddr = +$(ele).val()

        const selectedDevice = getSelected104SlaveDeviceCmd(formId)
        const slaveType = getSelected104SlaveTypeCmd(formId)

        /* Checking for Object Address and its range defined are in sequence and not mapped */
        let newObjectAddr = getLastObjectAddress(formId, checkObjAddr)

        /* current object address in input text box and expected new object address are same then return else change since it indicates that current object address is already mapped */
        if (newObjectAddr === checkObjAddr) {
            return
        }

        $(ele).val('')
        // $(ele).val(newObjectAddr)
        $(ele).focus()
    })

    $('form #modbusp1Cmd,form #modbusp2Cmd').on('focusout', function (e) {
        const ele = e.target

        const formId = $(ele).closest('form').attr('id')
        /**
         * Decrementing current modbus address for checking bcz current modbus
         * address shown on UI incremented value by 1.
         **/
        const checkCurrentModbusAddr = +$(ele).val()

        const currentModbusInputId = $(ele).attr('id')
        const currentModbusParameterName = currentModbusInputId
            .toLowerCase()
            .includes('p1')
            ? 'P1'
            : 'P2'

        const otherModbusInputId = currentModbusInputId
            .toLowerCase()
            .includes('p1')
            ? 'modbusp2Cmd'
            : 'modbusp1Cmd'
        const otherModbusAddr = +$(`#${formId} #${otherModbusInputId}`).val()
        const otherModbusParameterName = otherModbusInputId
            .toLowerCase()
            .includes('p1')
            ? 'P1'
            : 'P2'

        console.log(formId)

        const selectedDevice = getSelected104SlaveDeviceCmd(formId)
        const slaveType = getSelected104SlaveTypeCmd(formId)
        const rowidData = getModbusPointsByRowId('example1', 0, selectedDevice)

        const isModbusDataFormat32Bit =
            !rowidData[4].includes('Binary') &&
            !rowidData[4].includes('Signed Int16') &&
            !rowidData[4].includes('Unsigned Int16')

        let modbusStartAddress = +rowidData[5] + 1

        const modbusEndAddress = isModbusDataFormat32Bit
            ? +rowidData[5] + +rowidData[6] * 2 - 1 + 1
            : +rowidData[5] + +rowidData[6] - 1 + 1

        if ($(ele).val() === '') {
            // alert(`${currentModbusParameterName} can't be empty!`)
            return
        }

        /* Checking current modbus address is not mapped */
        let [newModbusAddr, remainingPoints] =
            getModbusLastAddressAndRemainingPointsCmd(
                formId,
                checkCurrentModbusAddr - 1
            )

        newModbusAddr += 1

        /* If new modbus address (from function) and current selected modbus address both are same then it indicates that current one is not mapped and it is corrent */
        if (newModbusAddr === checkCurrentModbusAddr) {
            /* In case of double command Modbus P1 and Modbus P2 should not be same */
            if (
                (slaveType == 22 || slaveType == 23) &&
                checkCurrentModbusAddr === otherModbusAddr
            ) {
                alert(
                    `Modbus Address of ${currentModbusParameterName} '${checkCurrentModbusAddr}' and ${otherModbusParameterName} '${otherModbusAddr}' can't be same`
                )
            } else {
                return
            }
        } else {
            alert(
                `Wrong modbus address '${checkCurrentModbusAddr}' for '${currentModbusParameterName}' !`
            )
            // alert(
            //     `Wrong modbus address '${
            //         checkCurrentModbusAddr + 1
            //     }' for '${currentModbusParameterName}' must be in range ${modbusStartAddress} to ${modbusEndAddress} !`
            // )
        }

        $(ele).val('')
    })

    // disabling page reload onform submit and add IEC104 command details
    $('#addCmdMapModalForm').on('submit', function (event) {
        event.preventDefault()

        const formId = 'addCmdMapModalForm'

        var formValues = $('#' + formId).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxMapCmdCall',
            value: 'add',
        })

        console.log(formValues)

        $.ajax({
            type: 'post',
            data: formValues,
            success: function (data) {
                if (data === 'fail') {
                    alert('Could not add Mapping.')
                } else if (
                    typeof data === 'string' &&
                    data.toLowerCase().includes('already present')
                ) {
                    alert(data)
                } else {
                    refreshTable(
                        'addCmdMapModal',
                        'iec104SlaveCmdMappingTable',
                        'example4',
                        data
                    )
                }
            },
        })
    })

    // disabling page reload onform submit and updates iec104 command mapping details
    $('#editCmdMapModalForm').on('submit', function (event) {
        event.preventDefault()

        const formId = 'editCmdMapModalForm'

        var formValues = $('#' + formId).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxMapCmdCall',
            value: 'edit',
        })

        console.log(formValues)

        $.ajax({
            type: 'post',
            data: formValues,
            success: function (data) {
                if (data === 'fail') {
                    alert('Could not add Mapping.')
                } else if (
                    typeof data === 'string' &&
                    data.toLowerCase().includes('already present')
                ) {
                    alert(data)
                } else {
                    refreshTable(
                        'editCmdMapModal',
                        'iec104SlaveCmdMappingTable',
                        'example4',
                        data
                    )
                }
            },
        })
    })
})

//delete mapping of iec104 command with modbus or analog/digital output and updates table
function deleteCmdMapping(mapid, device) {
    //ajax call to delete modbus device
    $.ajax({
        //dataType: "json", /* enable this to get json */
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxMapCmdCall: 'delete',
            mapid: mapid,
            device: device,
        },
        success: function (data) {
            if (data === 'fail') {
                alert('Could not delete mapping device.')
            } else {
                //reloads table
                refreshTable('', 'iec104SlaveCmdMappingTable', 'example4', data)
            }
        },
    })
}

/**
 * Returns selected 104 slave device for given formId
 * @param {String} formId
 * @returns
 */
function getSelected104SlaveDeviceCmd(formId) {
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavedeviceCmd'
        : 'eslavedeviceCmd'

    return $(`#${slaveTypeSelectId}`).val()
}

/**
 * Returns selected ASDU type for given formId
 * @param {String} formId
 * @returns
 */
function getSelected104SlaveTypeCmd(formId) {
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetypeCmd'
        : 'eslavetypeCmd'

    return +$(`#${slaveTypeSelectId}`).val()
}

/**
 * Returns first address in sequence from selected modbus string in sequence
 * and avialable modbus points.
 * If 'checkModbusAddr' is not null then it will check if the given modbus
 * addr is mapped or not, if mapped then returns new unmapped modbus addr
 * next in sequence else returns same.
 * @param {*} formId
 * @param {*} checkModbusAddr get current modbus address with decremented by 1. For e.g. for modbus coil address range1 to 10 on ui its range is shown from 2 to 11, but here in function it requires the decremented value of modbus address of ui
 * @returns
 */
function getModbusLastAddressAndRemainingPointsCmd(
    formId,
    checkModbusAddr = null
) {
    let mappedPoints = 0,
        noModbusAddrFound = true

    let returnModbusAddress = null,
        returnRemainingPoints = 0
    const rowid = getSelected104SlaveDeviceCmd(formId)
    const slaveType = getSelected104SlaveTypeCmd(formId)
    const rowidData = getModbusPointsByRowId('example1', 0, rowid)
    const isDoubleCommand = slaveType == 22 || slaveType == 23 ? true : false
    const mapid = formId.includes('add')
        ? -1
        : +$(`#${formId} #mapid_cmd`).val()
    const modbusArrList = getModbusAddressarray(
        +rowidData[5],
        +rowidData[6],
        rowidData[4]
    )
    const isModbusDataFormat32Bit =
        !rowidData[4].includes('Binary') &&
        !rowidData[4].includes('Signed Int16') &&
        !rowidData[4].includes('Unsigned Int16')

    let modbusStartAddress =
        checkModbusAddr != null && modbusArrList.includes(checkModbusAddr)
            ? checkModbusAddr
            : +rowidData[5]

    const modbusEndAddress = isModbusDataFormat32Bit
        ? +rowidData[5] + +rowidData[6] * 2 - 1
        : +rowidData[5] + +rowidData[6] - 1

    const availableModbusPoints = +rowidData[6]

    returnModbusAddress = modbusStartAddress
    returnRemainingPoints = +rowidData[6]

    if (MODBUS_CMD_MAPPED_DATA != null) {
        const mappedList = MODBUS_CMD_MAPPED_DATA
        // const mappedList = [
        //     ...new Set(
        //         getKeyByValue(
        //             MODBUS_CMD_MAPPED_DATA.filter(obj => {
        //                 return obj.mapid != mapid
        //             }),
        //             'modbus_addr'
        //         )
        //     ),
        // ]

        /* Iterating every modbus address for given row id and searching for its mapping */
        for (
            let index = modbusStartAddress, i = 0;
            index <= modbusEndAddress;
            index++, i++
        ) {
            const unmappedList = getConsecutiveArr(
                sortAscending(diffArray(modbusArrList, mappedList)),
                formId,
                index
            )

            /* Get no. of points mapped for a given modbus address, for ASDUs returns 1 for given modbus address i.e. current loop index */
            mappedPoints = MODBUS_CMD_MAPPED_DATA.filter(obj => {
                if (obj == index) {
                    return true
                }
                return false
            }).length
            // mappedPoints = MODBUS_CMD_MAPPED_DATA.filter(obj => {
            //     if (obj.modbus_addr == index && obj['mapid'] != mapid) {
            //         return true
            //     }
            //     return false
            // }).length

            if (mappedPoints == 0) {
                /* For Coil Status / Holding Register if current address has no mapping */

                returnModbusAddress = index

                /* Return unmapped list points same as remaining points for address type Structured */
                returnRemainingPoints = unmappedList.length
                noModbusAddrFound = false
                break
            }
        }

        if (noModbusAddrFound) {
            ;[returnModbusAddress, returnRemainingPoints] =
                getModbusLastAddressAndRemainingPointsCmd(formId, rowid)
        }
    } else {
        /* Calculating remaing points. Dividing by 2 in case of 32 bit modbus data format */
        let t1 = isModbusDataFormat32Bit
            ? (modbusStartAddress - +rowidData[5]) / 2
            : modbusStartAddress - +rowidData[5]

        returnRemainingPoints = availableModbusPoints - t1
    }

    console.log(
        `In CMD , unmapped modbus address : ${returnModbusAddress} and remaining points : ${returnRemainingPoints}`
    )

    return [returnModbusAddress, returnRemainingPoints]
}

function getLastObjectAddress(formId, findObjectAddrPoints = null) {
    let mappedPoints = 0
    let returnObjectAddress = null,
        unmappedObjAddrList = []

    const slaveType = getSelected104SlaveType(formId)

    const rowidData = getModbusPointsByRowId('example1', 0, rowid)
    const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    // const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false
    // let lastObjectAddr = OBJECT_ADDRESS_LIST != null ? OBJECT_ADDRESS_LIST.pop() :

    returnObjectAddress =
        findObjectAddrPoints != null
            ? findObjectAddrPoints
            : +$(`#${objectAddressId}`).attr('data-object-address')

    unmappedObjAddr = returnObjectAddress

    if (OBJECT_ADDRESS_LIST != null) {
        if (OBJECT_ADDRESS_LIST.includes(unmappedObjAddr)) {
            returnObjectAddress =
                +OBJECT_ADDRESS_LIST[OBJECT_ADDRESS_LIST.length - 1] + 1
        }
    }
    // console.log(returnObjectAddress)
    return returnObjectAddress
}

/**
 * Shows/Hide double point ASDU type if no. of points left is 1
 * @param {*} formId
 * @param {*} hide Default false. If true then hide / false then show
 */
function toggleDoubleCommandType(formId, hide = false) {
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetypeCmd'
        : 'eslavetypeCmd'

    const slaveType = getSelected104SlaveTypeCmd(formId)

    /* For address type structured and currently selected slave type is not Single Command and hide flag is true stating hiding all double point ASDU types from dropdown selection then set Single Command*/
    if (
        (slaveType != 22 || slaveType != 23) &&
        hide &&
        slaveTypeSelectId.includes('edit')
    ) {
        $(`#${slaveTypeSelectId}`).val('20').trigger('change')
    }
    $('#' + slaveTypeSelectId + ' option').each(function () {
        // console.log("inside objslavetype option eachh.......................");
        id = +$(this).val() //converting eg ('5') string  to number (5).

        if (id == 22 || id == 23) {
            if (hide) {
                $(this).hide()
            } else {
                $(this).show()
            }
        }
    })
}

/**
 * Show / Hide ASDU type as per given device
 * @param {*} res
 * @param {*} formId
 */
function showIEC104ObjectTypesCmd(res, formId) {
    const slaveDevice = res['device'],
        selectedSlaveType = res['slave_type']

    let modbusAddr = null,
        remainingModbusPoints = null

    const isDeviceModbus = slaveDevice.includes('DO-') ? false : true
    if (formId.includes('add')) {
        return
    }

    if (isDeviceModbus) {
        const [lastModbusAddr, remainingPoints] =
            getModbusLastAddressAndRemainingPointsCmd(formId)

        modbusAddr = lastModbusAddr
        remainingModbusPoints = remainingPoints

        console.log(
            `IN showIEC104ObjectTypesCmd modbus : ${modbusAddr} , remaining Points : ${remainingModbusPoints}`
        )
    }

    const slaveTypeSelectId = 'eslavetypeCmd'

    $('#' + slaveTypeSelectId + ' option').each(function () {
        const id = +$(this).val() //converting eg ('5') string  to number (5).
        if (isDeviceModbus) {
            /* For Modbus Selection */
            if (remainingModbusPoints <= 1 && (id === 22 || id === 23)) {
                $(this).hide()
            } else {
                $(this).show()
            }
        } else {
            /* For Digital Output */
            if (
                (id === 20 || id === 21) &&
                (selectedSlaveType === 20 || selectedSlaveType === 21)
            ) {
                $(this).show()
            } else if (
                (id === 22 || id === 23) &&
                (selectedSlaveType === 22 || selectedSlaveType === 23)
            ) {
                $(this).show()
            } else {
                $(this).hide()
            }
        }
    })
}
