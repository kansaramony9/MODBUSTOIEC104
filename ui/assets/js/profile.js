//reloads table on modal submit
function refreshTable(modalID, tableHTMLDivID, tableID, tableHTML) {
    modalID !== '' && $('#' + modalID).modal('hide')

    $('#' + tableHTMLDivID).empty()
    $('#' + tableHTMLDivID).html(tableHTML)
    setDatatableProperty(tableID)
}

function setDatatableProperty(id) {
    var tbody = $('#' + id + ' tbody')

    // if () {
    //     $('#example2').DataTable({ data: [] })
    //     return
    // }
    tbody.children().length === 0
        ? $('#' + id).DataTable({ data: [] })
        : $('#' + id).DataTable({})
}

//clears form input values on modal hide or form submit for multiple modal selectors
$('#modbusDeviceAddModal, #addMapModal, #editMapModal').on(
    'hidden.bs.modal',
    function (data) {
        $(this).find('form')[0].reset() // finds form element from modal and resets
        const formId = $(this).find('form').prop('id')
        console.log(formId)

        //deletes all ip ports row from modbus form added after modal close
        if (
            formId.toLowerCase().includes('modbus') &&
            $(`#${formId} #ipPortFieldDivGroup > div`).length > 0
        ) {
            // $(`#${formId} #ipPortFieldDivGroup`).empty()
            removeAllIPPortElements(formId)
        }
        $('#' + formId)
            .find('input:checkbox')
            .bootstrapToggle('off')
    }
)

// on modbus add/edit modal open
$('#modbusDeviceAddModal').on('show.bs.modal', function (data) {
    const formId = $(this).find('form').prop('id') //gets form id of modal
    console.log(formId)
    console.log($(`#${formId} #ipPortFieldDivGroup > div`).length)
    if (
        formId.toLowerCase().includes('modbus') &&
        $(`#${formId} #ipPortFieldDivGroup > div`).length <= 0
    ) {
        appendIPPortElement(formId)
        $(`#${formId} #modbusTcpIPField`).hide()
    }
})

$('window').on('load', function () {
    $('#doubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#edoubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#myDropdown .dropdown-menu').on({
        click: function (e) {
            e.stopPropagation()
        },
    })
})

$(function () {
    $('#myDropdown .dropdown-menu').on({
        click: function (e) {
            e.stopPropagation()
        },
    })

    // console.log($.fn.dataTable.isDataTable('#example2'))

    // if (!$.fn.dataTable.isDataTable($('#example1')[0])) {
    //     console.log('example1 is a datatable')
    // }

    // if (!$('#example1').DataTable().data().any()) {
    //     alert('Empty table')
    // }
    setDatatableProperty('example1')
    setDatatableProperty('example2')
    setDatatableProperty('example3')
})

/* Modbus Device Section starts */

function onFunctionTypeChange(ftypeID, dtypeID, llimitID, hlimitID) {
    // const ftype_name = $("#ftype").val();
    // const dtype_name = $("#dtype").val();

    const ftype_name = document.getElementById(ftypeID).value

    if (ftype_name === '1' || ftype_name === '2') {
        $('#' + llimitID).val('0')
        $('#' + hlimitID).val('1')
        $('#' + llimitID).prop('readonly', true)
        $('#' + hlimitID).prop('readonly', true)

        document.getElementById(dtypeID).value = 1
        $('#' + dtypeID + ' option').each(function () {
            if ($(this).val() !== '1') {
                $(this).hide()
            } else {
                $(this).show()
            }
        })
    } else {
        $('#' + llimitID).val('-100000')
        $('#' + hlimitID).val('100000')
        $('#' + llimitID).prop('readonly', false)
        $('#' + hlimitID).prop('readonly', false)

        document.getElementById(dtypeID).value = 2
        $('#' + dtypeID + ' option').each(function () {
            if ($(this).val() !== '1') {
                $(this).show()
            } else {
                $(this).hide()
            }
        })
    }
}

function onDataFormatChange(dataFormat, formId) {
    // const ftype_name = $("#ftype").val();
    // const dtype_name = $("#dtype").val();

    const llimitNameAttr = formId.toLowerCase().includes('edit')
        ? 'ellimit'
        : 'llimit'
    const llimitVal = $(`#${formId} input[name=${llimitNameAttr}]`).val()
    console.log(formId)
    console.log(llimitVal)
    console.log($(`#${formId} input[name=${llimitNameAttr}]`))
    console.log(dataFormat)
    if (+dataFormat === 3 || +dataFormat === 5) {
        $(`#${formId} input[name=${llimitNameAttr}]`).attr('min', 0)

        $(`#${formId} input[name=${llimitNameAttr}]`).val(
            llimitVal < 0 ? 0 : llimitVal
        )
    } else {
        $(`#${formId} input[name=${llimitNameAttr}]`).removeAttr('min')
        // $(`#${formId} input[name=${llimitNameAttr}]`).attr({
        //     min: -100000,
        // })
        $(`#${formId} input[name=${llimitNameAttr}]`).val(-100000)
    }
}
function onConnectionTypeChange(connectionType, modalId) {
    // const ftype_name = $("#ftype").val();
    // const dtype_name = $("#dtype").val();
    const formId = modalId.toLowerCase().includes('add')
        ? 'addModbusModalForm'
        : 'editModbusModalForm'

    console.log(formId)
    //hides if selected connection type is modbus serial
    if (+connectionType === 1) {
        // $(`#${formId} #ipPortFieldDivGroup`).empty() //removes all ip&port fields from modbus add/edit form
        removeAllIPPortElements(formId)
        $(`#${modalId} #modbusTcpIPField`).hide()
        $(`#${modalId} #modbusTcpPortField`).hide()
        $(`#${modalId} #modbusTcpIPField input`).val('')
        $(`#${modalId} #modbusTcpPortField input`).val('')
        $(`#${modalId} #modbusTcpIPField input`).attr('required', false)
        $(`#${modalId} #modbusTcpPortField input`).attr('required', false)
    } else {
        $(`#${modalId} #modbusTcpIPField`).show()
        $(`#${modalId} #modbusTcpPortField`).show()
        $(`#${modalId} #modbusTcpIPField input`).attr('required', true)
        $(`#${modalId} #modbusTcpPortField input`).attr('required', true)

        if (
            formId.toLowerCase().includes('modbus') &&
            $(`#${formId} #ipPortFieldDivGroup > div`).length <= 0
        ) {
            appendIPPortElement(formId)
        }
    }
}

//retrieves modbus device info
function getModbusDeviceInfo(rwid) {
    $('#rowid').val(rwid)
    const formId = 'editModbusModalForm'
    removeAllIPPortElements(formId)

    //ajax call to get modbus device info for particular id
    $.ajax({
        dataType: 'json',
        type: 'post',
        // url: "editrow.php?rwid=" + rwid,  /* data is received from the page itself see $_POST condition in php */
        data: {
            getDeviceDetails: rwid,
        }, //
        success: function (result) {
            // console.log(result)

            if (+result['connection_type'] == 2) {
                result['ipPortList'].forEach(ipPort => {
                    const ipPortId = appendIPPortElement(formId)
                    $(`#${formId} #ip${ipPortId}`).val(ipPort['ip'])
                    $(`#${formId} #port${ipPortId}`).val(ipPort['port'])
                })
            }

            //assigning values to input elements for modbus edit modal for rwid
            $('#esadd').val(result['sid'])
            $('#edesc').val(result['description'])
            $('#eftype').val(result['fun'])
            $('#edtype').val(result['data_format']).trigger('change')
            $('#estartadd').val(result['sadd'])
            $('#epoint').val(result['points'])
            $('#ellimit').val(result['lower_limit'])
            $('#eulimit').val(result['upper_limit'])
            $('#econnection_type')
                .val(result['connection_type'])
                .trigger('change')

            //onFunctionTypeChange('eftype', 'edtype', 'ellimit', 'eulimit')
        },
    })
}

$(function () {
    // disabling page reload onform submit and updates modbus device
    $('#editModbusModalForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = $(this).serializeArray()
        const formId = $(this).prop('id')

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxModbusCall',
            value: 'edit',
        })

        //adding ipPort List count if present
        if (
            $(`#${formId} #ipPortFieldDivGroup > div`).length &&
            $(`#${formId} #ipPortFieldDivGroup > div`).length > 0
        ) {
            formValues.push({
                name: 'totalIPs',
                value: $(`#${formId} #ipPortFieldDivGroup > div`).length,
            })
        }

        console.log(formValues)

        //ajax call to update modbus device info.(since url is not defined it is handled on the same php)
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues, //$("#editModbusModalForm").serialize(), //form serialize will send all the data to the server side in json formate, so there is no need to send data seperately.
            success: function (data) {
                // let html = JSON.parse(data)
                if (data === 'fail') {
                    alert('Could not update modbus device.')
                } else if (
                    typeof data === 'string' &&
                    data.toLowerCase().includes('already present')
                ) {
                    alert(data)
                } else {
                    refreshTable(
                        'modbusDeviceEditModal',
                        'modbusDeviceTable',
                        'example1',
                        data
                    )

                    // refreshTable(
                    //     'modbusDeviceEditModal',
                    //     'iec104SlaveMappingTable',
                    //     'example3',
                    //     html['IEC104_Table']
                    // )
                }
            },
        })
    })

    // disabling page reload onform submit and adds modbus device
    $('#addModbusModalForm').on('submit', function (event) {
        event.preventDefault()

        //retrieves form value
        var formValues = $(this).serializeArray()

        const formId = $(this).prop('id')

        console.log(formId)
        console.log($(`#${formId} #ipPortFieldDivGroup > div`).length)
        //adding ipPort List count if present
        if (
            $(`#${formId} #ipPortFieldDivGroup > div`).length &&
            $(`#${formId} #ipPortFieldDivGroup > div`).length > 0
        ) {
            formValues.push({
                name: 'totalIPs',
                value: $(`#${formId} #ipPortFieldDivGroup > div`).length,
            })
        }
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxModbusCall',
            value: 'add',
        })

        console.log(formValues)

        //ajax call to add modbus device
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues,
            success: function (data) {
                if (data === 'fail') {
                    alert('Could not update modbus device.')
                } else if (
                    typeof data === 'string' &&
                    data.toLowerCase().includes('already present')
                ) {
                    alert(data)
                } else {
                    //reloads table
                    refreshTable(
                        'modbusDeviceAddModal',
                        'modbusDeviceTable',
                        'example1',
                        data
                    )
                }
            },
        })
    })
})

function deleteModbusDevice(rowid) {
    //ajax call to delete modbus device
    $.ajax({
        //dataType: "json", /* enable this to get json */
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxModbusCall: 'delete',
            rowid: rowid,
        },
        success: function (data) {
            if (data === 'fail') {
                alert('Could not delete modbus device.')
            } else {
                jsonData = JSON.parse(data)

                //reloads table
                refreshTable(
                    '',
                    'modbusDeviceTable',
                    'example1',
                    jsonData['Modbus_Table']
                )

                refreshTable(
                    '',
                    'iec104SlaveMappingTable',
                    'example3',
                    jsonData['IEC104_Table']
                )
            }
        },
    })
}
/* Modbus Device Section ends */

/* AIDI Section starts */

function onChangeAIDIType(eTypeID) {
    if ($('#' + eTypeID).val() === '1') {
        $('#edescription').val('4-20 mA')
    } else {
        $('#edescription').val('0-10 V')
    }
}

//checks for editaidimodal when clicked outside of modal area and hides it
$(window).on('click', function (event) {
    let modal = $('#editaidiModal')[0] //returns the first occurence of DOM element

    if (event.target === modal) {
        $('#' + event.target.id).modal('hide') //$('#editaidiModal').hide() freezes the screen so using "modal('hide')"
    }
})

//retrieves aidi device info
function getaidiDetails(ai) {
    //ajax call to get modbus device info for particular id
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: {
            getaidiDetails: ai,
        }, //
        success: function (jsonData) {
            //assigning values to input elements for modbus edit modal for rwid

            console.log(jsonData)
            $('#echannel').val(jsonData['channel'])
            $('#etype').val(jsonData['type'])
            $('#edescription').val(jsonData['description'])
            $('#eaidillimit').val(jsonData['lower_limit'])
            $('#eaidiulimit').val(jsonData['upper_limit'])
            $('#erowid').val(jsonData['rowid'])
        },
    })
}

//retrieves gpio of digital input
function getGPIODetails(ai, formId) {
    //ajax call to get gpio no given digital input
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: {
            getaidiDetails: ai,
        }, //
        success: function (jsonData) {
            //assigning values to input elements for modbus edit modal for rwid

            console.log(jsonData)
            $('#egpiochannel').val(jsonData['channel'])
            $('#egpiono').val(jsonData['gpio_no'])
            $(`#${formId} #erowid`).val(jsonData['rowid'])
        },
    })
}

$(function () {
    // disabling page reload onform submit and updates aidi
    $('#editaidiModalForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = $('#editaidiModalForm').serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxAIDICall',
            value: 'edit',
        })

        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues, //$("#editModbusModalForm").serialize(), //form serialize will send all the data to the server side in json formate, so there is no need to send data seperately.
            success: function (data) {
                if (data === 'fail') {
                    alert('Could not update modbus device.')
                } else {
                    refreshTable('editaidiModal', 'aidiTable', 'example2', data)
                }
            },
        })
    })

    //gpio update form on submit event
    $('#editGPIOModalForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = $('#editGPIOModalForm').serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxAIDICall',
            value: 'editgpio',
        })

        console.log(event.target.id)
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues, //$("#editModbusModalForm").serialize(), //form serialize will send all the data to the server side in json formate, so there is no need to send data seperately.
            success: function (data) {
                $(`#${event.target.id}`).closest('.modal').modal('hide')

                if (data === 'fail') {
                    alert('Could not update modbus device.')
                } else {
                    refreshTable('editaidiModal', 'aidiTable', 'example2', data)
                }
            },
        })
    })
})

/* AIDI Device Section ends */

/* Map Section starts */

function updateSecondDIDropdown(doubleTypeInputID, result, deviceName = '') {
    selectOption = new Option('Select', '', true, false)
    $('#' + doubleTypeInputID).empty() //clearing previous device list

    $('#' + doubleTypeInputID)
        .append(selectOption)
        .trigger('change')

    result.forEach(function (value, index, array) {
        newOption = new Option(value, value, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user
        if (value.toString().includes('DI') && value.toString() != deviceName) {
            $('#' + doubleTypeInputID)
                .append(newOption)
                .trigger('change')
        }
    })
}

function getUnmappedDeviceList(updateListFunction) {
    $.ajax({
        type: 'post',
        data: {
            getUnmappedList: '1',
        },
        success: function (result) {
            console.log(result)
            result = JSON.parse(result) //converting to array
            updateListFunction(result)
        },
    })
}

function update104SlaveTypesList(
    slaveType,
    deviceName,
    slaveTypeSelectId,
    lowerID,
    upperID,
    percID,
    shortPulseID,
    longPulseID,
    pointID,
    doubleTypeRowID,
    doubleTypeInputID
) {
    if (!deviceName.includes('DI')) {
        //If Modbus or AI
        // console.log(`deviceName :: ${deviceName}`)
        if (!deviceName.includes('AI')) {
            $('#' + pointID).prop('readonly', false)
            $.ajax({
                dataType: 'json' /* enable this to get json */,
                type: 'post',
                data: { getFunctionType: deviceName },
                success: function (data) {
                    let funcType = data['fun']
                    let points = data['points']

                    //setting max points to be mapped
                    $('#' + pointID).prop('max', points)

                    // console.log(
                    //     `max of input after set ::${$('#' + pointID).prop(
                    //         'max'
                    //     )}`
                    // )

                    //if Read Holding / Input Register
                    if (funcType == 3 || funcType == 4) {
                        deviceName = 'AI'
                    } //if Read Coil / Discrete Input
                    else if (funcType == 1 || funcType == 2) {
                        deviceName = 'DI'
                    }
                    changeMapModalInputProperties(
                        slaveType,
                        deviceName,
                        slaveTypeSelectId,
                        doubleTypeInputID,
                        lowerID,
                        upperID,
                        percID,
                        shortPulseID,
                        longPulseID
                    )
                },
            })
        } else {
            $('#' + pointID).prop('readonly', true)
            $('#' + pointID).val('1')

            changeMapModalInputProperties(
                slaveType,
                deviceName,
                slaveTypeSelectId,
                doubleTypeInputID,
                lowerID,
                upperID,
                percID,
                shortPulseID,
                longPulseID
            )
        }
    } else {
        // if DI

        // $('#' + doubleTypeInputID + ' option').each(function () {
        //     if ($(this).val() === deviceName) {
        //         $(this).hide()
        //     } else {
        //         $(this).show()
        //     }
        // })
        $('#' + pointID).prop('readonly', true)
        $('#' + pointID).val('1')

        getUnmappedDeviceList(result => {
            updateSecondDIDropdown(doubleTypeInputID, result, deviceName)

            changeMapModalInputProperties(
                slaveType,
                deviceName,
                slaveTypeSelectId,
                doubleTypeInputID,
                lowerID,
                upperID,
                percID,
                shortPulseID,
                longPulseID
            )
        })
    }

    //if device selected for mapping is modbus then get function type for changing asdu types
    if (!deviceName.includes('AI') && !deviceName.includes('DI')) {
    }
    //passing callback function to be executed after unmapped list is received
}

function changeMapModalInputProperties(
    slaveType,
    deviceName,
    slaveTypeSelectId,
    doubleTypeInputID,
    lowerID,
    upperID,
    percID,
    shortPulseID,
    longPulseID
) {
    // console.log(
    //     `lowerID ${lowerID}\n upperID ${upperID}\npercID ${percID}\nshortPulseID ${shortPulseID}\nlongPulseID ${longPulseID}\n deviceName ${deviceName}`
    // )
    let stype = +slaveType
    doubleTypeOptionLength = $('#' + doubleTypeInputID + ' > option').length
    deviceSplit = deviceName.split('-')
    // $('#' + slaveTypeSelectId + ' option').each(function () {
    //     // console.log("inside objslavetype option eachh.......................");
    //     id = +$(this).val() //converting eg ('5') string  to number (5).

    //     if (
    //         deviceName.includes('DI') &&
    //         ((deviceName.includes('-') &&
    //             doubleTypeOptionLength == 1 &&
    //             id > 3) ||
    //             id > 6) //if there ane no di left then hide double point datatype also
    //     ) {
    //         $(this).hide()
    //     } else if (deviceSplit[0] === 'AI' && id < 7) {
    //         $(this).hide()
    //     } else {
    //         if (
    //             deviceName.includes('DI-') &&
    //             (slaveType === 4 || slaveType === 5 || slaveType === 6)
    //         ) {
    //             if (id === slaveType) {
    //                 $(this).show()
    //             } else {
    //                 $(this).hide()
    //             }
    //         } else {
    //             $(this).show()
    //         }
    //     }
    // })
    //$('#' + slaveTypeSelectId).val('')
    if (deviceName.includes('DI') || (stype > 0 && stype < 7)) {
        $('#' + lowerID).prop('readonly', true)
        $('#' + upperID).prop('readonly', true)
        $('#' + percID).prop('readonly', true)
        $('#' + shortPulseID).prop('readonly', true)
        $('#' + longPulseID).prop('readonly', true)

        //update value only while adding map
        if (!lowerID.includes('elower')) {
            $('#' + lowerID).val('0')
            $('#' + upperID).val('0')
            $('#' + percID).val('0')
            $('#' + shortPulseID).val('3000')
            $('#' + longPulseID).val('5000')
        }
    } else {
        //update value only while adding map
        if (!lowerID.includes('elower')) {
            $('#' + lowerID).val(-100000)
            $('#' + upperID).val(100000)
            $('#' + percID).val(10)
        }
        $('#' + lowerID).prop('readonly', false)
        $('#' + upperID).prop('readonly', false)
        $('#' + percID).prop('readonly', false)
        $('#' + shortPulseID).prop('readonly', false)
        $('#' + longPulseID).prop('readonly', false)
    }
}

function getMapDetails(mapid) {
    $('#mapid').val(mapid)
    $('#edoubleTypeRow').hide()
    periodicIntervalList = ['No Periodic', 'Periodic 1']
    $.ajax({
        // url: 'editmap.php?mapid=' + mapid,
        type: 'post',
        dataType: 'json',
        data: { getMappingDetails: mapid },
        success: function (result) {
            // ip1 = JSON.parse(result)
            ip1 = result
            stypee = ip1['slave_type']

            devicee = ip1['device']

            $('#eslavedevice').val(ip1['device'])
            $('#eslavedesc').val(ip1['description'])
            $('#eslavetype').val(ip1['slave_type'])
            $('#eslaveadd').val(ip1['address_type'])
            $('#eobjectadd').val(ip1['object_address'])
            $('#enopoints').val(ip1['points'])
            $('#elower').val(ip1['lower_limit'])
            $('#eupper').val(ip1['upper_limit'])
            $('#egroup').val(ip1['group_id'])
            $('#eperiodic').val(ip1['periodic_level'])
            $('#epercentage').val(ip1['percentage'])
            $('#eshort').val(ip1['short_time'])
            $('#eobjEventLog').bootstrapToggle(ip1['event_log'] ? 'on' : 'off')
            $('#elong').val(ip1['long_time'])
            update104SlaveTypesList(
                stypee,
                devicee,
                'eslavetype',
                'elower',
                'eupper',
                'epercentage',
                'eshort',
                'elong',
                'enopoints',
                'edoubleTypeRow',
                'edoubleType'
            )
            // changeMapModalInputProperties(
            //     stypee,
            //     devicee,
            //     'eslavetype',
            //     'elower',
            //     'eupper',
            //     'epercentage',
            //     'eshort',
            //     'elong'
            // )

            // deviceSplit = devicee.split('-')
            // if (!devicee.includes('DI')) {
            //     //If Modbus or AI
            //     $('#enopoints').val('1')

            //     d = devicee.includes('AI')
            //         ? $('#enopoints').prop('readonly', true)
            //         : $('#enopoints').prop('readonly', false)

            //     $('#edoubleTypeRow').hide()
            // } else {
            //     //passing callback function to be executed after unmapped list is received
            //     if (devicee.includes('|')) {
            //         getUnmappedDeviceList(result => {
            //             console.log(result)

            //             updateSecondDIDropdown('edoubleType', result)
            //         })
            //     }
            //     $('#enopoints').prop('readonly', false)
            // }
            //------fffffffffffff
            // $('#eslavetype option').each(function () {
            //     // console.log("inside objslavetype option eachh.......................");
            //     id = +$(this).val() //converting eg ('5') string  to number (5).
            //     console.log(id)

            //     if (deviceSplit[0] === 'DI' && id > 6) {
            //         $(this).hide()
            //     } else if (deviceSplit[0] === 'AI' && id < 7) {
            //         $(this).hide()
            //     } else {
            //         if (
            //             deviceSplit[0] === 'DI' &&
            //             (stypee === '4' || stypee === '5' || stypee === '6')
            //         ) {
            //             if ($(this).val() === stypee) {
            //                 $(this).show()
            //             } else {
            //                 $(this).hide()
            //             }
            //         } else {
            //             $(this).show()
            //         }
            //     }
            // })
        },
    })
}

//delete mapping of iec104 with modbus or analog/digital and updates table
function deleteMapping(mapid, device) {
    //ajax call to delete modbus device
    $.ajax({
        //dataType: "json", /* enable this to get json */
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxMapCall: 'delete',
            mapid: mapid,
            device: device,
        },
        success: function (data) {
            if (data === 'fail') {
                alert('Could not delete mapping device.')
            } else {
                //reloads table
                refreshTable('', 'iec104SlaveMappingTable', 'example3', data)
            }
        },
    })
}

/**
 *
 * @param {*} tableId datatable tableId
 * @param {*} columnId
 * @param {*} rowid
 * @returns
 */

function getModbusPointsByRowId(tableId, columnId, rowid) {
    let points = false
    $(`#${tableId}`)
        .DataTable()
        .rows()
        .every(function (rowIdx, tableLoop, rowLoop) {
            const d = this.data()
            if (rowid === d[columnId]) {
                points = +d[6]
            }
        })
    return points
}
function getSlaveType(
    typee,
    slaveDeviceID,
    slaveTypeInputID,
    slaveTypeRowID,
    pointsID
) {
    selectedDevice = $(slaveDeviceID).val()
    console.log('Slave type changed')

    $(slaveTypeInputID + ' option').each(function () {
        
        $(this).show()
        
    })
    // if (
    //     selectedDevice.includes('DI-') &&
    //     (typee === '4' || typee === '5' || typee === '6')
    // ) {
    //     $(slaveTypeInputID).prop('required', true)
    //     $(slaveTypeInputID + ' option').each(function () {
    //         if ($(this).val() === selectedDevice) {
    //             $(this).hide()
    //         } else {
    //             $(this).show()
    //         }
    //     })
    //     $(slaveTypeRowID).show()
    // } else if (
    //     !selectedDevice.includes('DI-') &&
    //     !selectedDevice.includes('AI-') &&
    //     +typee < 7
    // ) {
    //     const selectedRowId = $(slaveDeviceID).val()
    //     const modbusPoints = getModbusPointsByRowId(
    //         'example1',
    //         0,
    //         selectedRowId
    //     )
    //     const maxPointsAllowed =
    //         typee === '4' || typee === '5' || typee === '6'
    //             ? Math.floor($(pointsID).attr('max') / 2)
    //             : modbusPoints

    //     // console.log('Modbus double point')
    //     // console.log(modbusPoints)
    //     // console.log(selectedRowId)
    //     // console.log(maxPointsAllowed)

    //     $(pointsID).val(maxPointsAllowed)
    //     $(pointsID).attr('max', maxPointsAllowed)
    // } else {
    //     $(slaveTypeInputID).prop('required', false)
    //     $(slaveTypeInputID).val('')
    //     $(slaveTypeRowID).hide()
    // }
}

$(function () {
    $('#doubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#edoubleTypeRow').hide() //disabling Double-point selection on first page load for"edit Map"

    //update Add map dropdown list showing unmapped devices,AI/DI, modbus
    $('#addMapButton').on('click', function () {
        getUnmappedDeviceList(result => {
            console.log(result)
            $('#objslavedevice').empty() //clearing previous device list

            selectOption = new Option('Select', '', true, false)
            $('#objslavedevice').append(selectOption)

            //adding updated unmapped list
            result.forEach(function (value, index, array) {
                const opttxt = value
                const optVal =
                    value.toLowerCase().includes('ai') ||
                    value.toLowerCase().includes('di')
                        ? value
                        : value.split('-')[0]
                // const optVal = value.split('-')[0] //original here option value will contain only 'AI' or 'DI' instead of 'AI-1' or 'DI-2'
                newOption = new Option(opttxt, optVal, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user
                $('#objslavedevice').append(newOption)
            })
            updateSecondDIDropdown('objdoubleType', result)
            $('#doubleTypeRow').hide()
        })

        // $.ajax({
        //     type: 'post',
        //     data: {
        //         getUnmappedList: '1',
        //     },
        //     success: function (result) {
        //         result = JSON.parse(result) //converting to array

        // $('#objslavedevice').empty() //clearing previous device list

        // selectOption = new Option('Select', '', true, false)
        // $('#objslavedevice').append(selectOption).trigger('change')
        // $('#objdoubleType').append(selectOption).trigger('change')

        // //adding updated unmapped list
        // result.forEach(function (value, index, array) {
        //     newOption = new Option(value, value, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user
        //     $('#objslavedevice').append(newOption).trigger('change')
        // })

        // $('#objdoubleType').empty() //clearing previous device list

        // result.forEach(function (value, index, array) {
        //     newOption = new Option(value, value, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user
        //     if (value.includes('DI')) {
        //         $('#objdoubleType').append(newOption).trigger('change')
        //     }
        // })

        //     },
        // })
    })

    //on slave device change for add map
    $('#objslavedevice').on('change', function () {
        $('#objslavetype').val('')
        var add_deviceName = this.value
        var stype = ''
        console.log('slave type cchanged')
        // if (add_deviceName.includes('DI') || (stype > 0 && stype < 7)) {
        //     $('#objlower').val('0')
        //     $('#objupper').val('0')
        //     $('#objpercentage').val('0')
        //     $('#objshort').val('3000')
        //     $('#objlong').val('5000')
        // } else {
        //     console.log(deviceName)

        //     $('#objlower').val(-100000)
        //     $('#objupper').val(100000)
        //     $('#objpercentage').val(10)
        // }

        update104SlaveTypesList(
            '',
            add_deviceName,
            'objslavetype',
            'objlower',
            'objupper',
            'objpercentage',
            'objshort',
            'objlong',
            'objpoint',
            'doubleTypeRow',
            'objdoubleType'
        )

        // console.log(add_deviceName)
    })

    // disabling page reload onform submit and add mapping details
    $('#addMapModalForm').on('submit', function (event) {
        event.preventDefault()

        let eventLogKeyPresent = false
        var formValues = $('#addMapModalForm').serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxMapCall',
            value: 'add',
        })
        console.log(
            $('#addMapModalForm input[name="event_log"]').prop('checked')
        )

        for (const key in formValues) {
            if (formValues[key].name.includes('event_log')) {
                formValues[key].value = formValues[key].value === 'on' ? 1 : 0
                eventLogKeyPresent = true
            }
        }

        //for submitting without changing event log switch
        if (!eventLogKeyPresent) {
            formValues.push({
                name: 'event_log',
                value: $('#addMapModalForm input[name="event_log"]').prop(
                    'checked'
                )
                    ? 1
                    : 0,
            })
        }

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
                        'addMapModal',
                        'iec104SlaveMappingTable',
                        'example3',
                        data
                    )
                }
            },
        })
    })
    // disabling page reload onform submit and updates mapping details
    $('#editMapModalForm').on('submit', function (event) {
        event.preventDefault()

        let eventLogKeyPresent = false
        var formValues = $('#editMapModalForm').serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxMapCall',
            value: 'edit',
        })

        for (const key in formValues) {
            if (formValues[key].name.includes('event_log')) {
                formValues[key].value = formValues[key].value === 'on' ? 1 : 0
                eventLogKeyPresent = true
            }
        }

        //for submitting without changing event log switch
        if (!eventLogKeyPresent) {
            formValues.push({
                name: 'event_log',
                value: $('#addMapModalForm input[name="event_log"]').prop(
                    'checked'
                )
                    ? 1
                    : 0,
            })
        }
        console.log(formValues)
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues, //$("#editModbusModalForm").serialize(), //form serialize will send all the data to the server side in json formate, so there is no need to send data seperately.
            success: function (data) {
                if (data === 'fail') {
                    alert('Could not update Mapping.')
                } else if (
                    typeof data === 'string' &&
                    data.toLowerCase().includes('already present')
                ) {
                    alert(data)
                } else {
                    refreshTable(
                        'editMapModal',
                        'iec104SlaveMappingTable',
                        'example3',
                        data
                    )
                }
            },
        })
    })
})

/* Map Section ends */

function closed() {
    window.location.href = 'profile.php'
}
