function getToggleValue(targetId) {
    return $('#' + targetId)
        .closest('div')
        .hasClass('off')
        ? 'off'
        : 'on'
}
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
        $(`#${formId} #mapid`).val(-1)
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
            console.log(result)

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

        //to differentiate ajax call for phpmo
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
let MODBUS_MAPPED_DATA = null,
    OBJECT_ADDRESS_LIST = null
function getSelected104SlaveDevice(formId) {
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavedevice'
        : 'eslavedevice'

    return $(`#${slaveTypeSelectId}`).val()
}

function getSelected104SlaveType(formId) {
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'

    return +$(`#${slaveTypeSelectId}`).val()
}

function getSelectedAddressType(formId) {
    const addressTypeSelectId = formId.includes('add')
        ? 'objslaveaddtype'
        : 'eslaveadd'

    return +$(`#${addressTypeSelectId}`).val()
}

function isBitMaskingEnabled(formId) {
    console.log($(`#${formId} #bitMasking`))
    console.log($(`#${formId} #bitMasking`).closest('div'))
    return $(`#${formId} #bitMasking`).closest('div').hasClass('off')
        ? false
        : true
}

function getUnstructuredRowCount(formId) {
    const addressType = getSelectedAddressType(formId)

    if (addressType != 0) {
        return
    }

    return $(`#${formId} #modbusIEC104AddrMapDiv  div[data-row-id]`).length
}
function updateSecondDIDropdown(formId, result, deviceName = '') {
    const doubleTypeInputID = formId.includes('add')
        ? 'objdoubleType'
        : 'edoubleType'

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
            // console.log(result)
            result = JSON.parse(result) //converting to array
            updateListFunction(result)
        },
    })
}

function getRowIdMappedList(rowid, callback = null) {
    $.ajax({
        type: 'post',
        data: {
            getModbusAddrMapList: rowid,
        },
        success: function (result) {
            result = JSON.parse(result) //converting to array
            console.log(result)
            if (callback) {
                callback(result)
            }
        },
    })
}

function getObjectAddressList(callback = null, mapid = -1) {
    console.log('Getting Object Address list')
    $.ajax({
        type: 'post',
        data: {
            getObjectAddressList: '1',
            mapid: -1,
        },
        success: function (result) {
            result = JSON.parse(result.trim())
            console.log(Array.isArray(result))
            if (!Array.isArray(result)) {
                result = []
            }

            if (callback) {
                callback(result)
            }
        },
    })
}
function update104SlaveTypesList(
    slaveType,
    deviceName,
    formId,
    modbusData = null
) {
    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'

    console.log(
        `update104SlaveTypesList(), Device Changed, device name :: ${deviceName}`
    )

    /* If Modbus or Analog Input */
    if (!deviceName.includes('DI')) {
        if (!deviceName.includes('AI')) {
            $('#' + pointsId).prop('readonly', false)

            $(`#${formId} #modbusAddress`).attr({
                min: +modbusData[5],
                max: +modbusData[5] + +modbusData[6],
            })
            //if Read Holding / Input Register
            if (modbusData[2].toLowerCase().includes('register')) {
                deviceName = 'AI'
            } //if Read Coil / Discrete Input
            else {
                deviceName = 'DI'
            }

            // showIEC104ObjectTypes(slaveType, deviceName, formId)
            // changeMapModalInputProperties(
            //     slaveType,
            //     deviceName,
            //     formId,
            //     modbusData
            // )
        } else {
            $('#' + pointsId).prop('readonly', true)
            $('#' + pointsId).val('1')
        }
    } else {
        // if DI

        $('#' + pointsId).prop('readonly', true)
        $('#' + pointsId).val('1')

        getUnmappedDeviceList(result => {
            updateSecondDIDropdown(formId, result, deviceName)
        })
    }
    console.log(
        `update104SlaveTypesList() , Slave Type : ${slaveType} , Device Name : ${deviceName}, formId : ${formId}`
    )

    showIEC104ObjectTypes(slaveType, deviceName, formId)
    changeMapModalInputProperties(slaveType, deviceName, formId, modbusData)
}

function update104SlaveTypesList1(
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
        const formId = $(`#${slaveTypeSelectId}`).closest('form').attr('id')
        const addressTypeId = formId.includes('add')
            ? 'objslaveaddtype'
            : 'eslaveadd'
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
                        $(`#${formId} #bitMaskingRow`).show() //show bitmasking row for modbus registers
                        $(`#${formId} #bitMasking`).bootstrapToggle('off')
                    } //if Read Coil / Discrete Input
                    else if (funcType == 1 || funcType == 2) {
                        deviceName = 'DI'
                        $(`#${formId} #bitMaskingRow`).hide() //show bitmasking row for modbus coil
                    }

                    $(`#${formId} #${addressTypeId}`)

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
}

function showIEC104ObjectTypes(slaveType, deviceName, formId) {
    const doubleTypeInputID = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'
    doubleTypeOptionLength = $('#' + doubleTypeInputID + ' > option').length
    deviceSplit = deviceName.split('-')
    console.log(`showIEC104ObjectTypes(), deviceSplit[0] : ${deviceSplit[0]}`)
    $('#' + slaveTypeSelectId + ' option').each(function () {
        // console.log("inside objslavetype option eachh.......................");
        id = +$(this).val() //converting eg ('5') string  to number (5).

        if (
            deviceName.includes('DI') &&
            ((deviceName.includes('-') &&
                doubleTypeOptionLength == 1 &&
                id > 3) ||
                id > 6) //if there ane no di left then hide double point datatype also
        ) {
            $(this).hide()
        } else if (deviceSplit[0] === 'AI' && id < 7) {
            $(this).hide()
        } else {
            if (
                deviceName.includes('DI-') &&
                (slaveType === 4 || slaveType === 5 || slaveType === 6)
            ) {
                if (id === slaveType) {
                    $(this).show()
                } else {
                    $(this).hide()
                }
            } else {
                $(this).show()
            }
        }
    })
}

function toggleSinglePointTypes(formId, hide = false) {
    const doubleTypeInputID = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'

    $('#' + slaveTypeSelectId + ' option').each(function () {
        // console.log("inside objslavetype option eachh.......................");
        id = +$(this).val() //converting eg ('5') string  to number (5).

        if (id >= 4 && id <= 6) {
            if (hide) {
                $(this).hide()
            } else {
                $(this).show()
            }
        }
    })
}
function setMapDefaultInputProperties(formId) {
    const bitMaskingRowId = 'bitMaskingRow'
    const bitMaskingId = 'bitMasking'

    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'
    const doublePointRowId = formId.includes('add')
        ? 'doubleTypeRow'
        : 'edoubleTypeRow'
    const doublePointSelectId = formId.includes('add')
        ? 'objdoubleType'
        : 'edoubleType'
    const addressTypeSelectId = formId.includes('add')
        ? 'objslaveaddtype'
        : 'eslaveadd'
    const addressDivId = 'structuredBlockAddr'
    const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    const pointsDivId = 'structuredBlockPonts'
    const unstructuredBlockDivId = 'unstructuredBlock'
    const modbusAddrBlockDivId = 'modbusBlockAddr'
    const modbusAddressId = 'modbusAddress'
    const startBitPointRowId = 'structuredBitMaskingStartPoint'

    /* Setting bitmasking disabled default*/
    $(`#${formId} #${bitMaskingId}`).bootstrapToggle('off')

    /*hide bitmasking row default */
    $(`#${formId} #${bitMaskingRowId}`).hide()

    /* Hiding Double Point Dropdown Row default */
    $(`#${doublePointRowId}`).hide()

    /* Modbus address block hiding Default */
    $(`#${formId} #${modbusAddrBlockDivId}`).hide()

    /* Removing  required attribute from startbit no default*/
    $(`#${formId} #${modbusAddressId}`).attr('required', false)

    /* Hiding start bit input box default */
    $(`#${formId} #${startBitPointRowId}`).hide()

    /* Removing  required attribute from startbit no default */
    $(`#${formId} #modbusStartBitNo`).attr('required', false)

    /* Hiding Unstructured Mapping block By default */
    $(`#${formId} #${unstructuredBlockDivId}`).hide()

    /* Showing Object IEC104 Address by default */
    $(`#${formId} #${addressDivId}`).show()
}
function changeMapModalInputProperties(
    slaveType,
    deviceName,
    formId,
    modbusData = null
) {
    console.log('changeMapModalInputProperties() new : Device changed')
    // console.log(
    //     `lowerID ${lowerID}\n upperID ${upperID}\npercID ${percID}\nshortPulseID ${shortPulseID}\nlongPulseID ${longPulseID}\n deviceName ${deviceName}`
    // )
    let stype = +slaveType

    const descriptionId = formId.includes('add') ? 'objslavedesc' : 'eslavedesc'
    const bitMaskingRowId = 'bitMaskingRow'
    const bitMaskingId = 'bitMasking'

    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'
    const doublePointRowId = formId.includes('add')
        ? 'doubleTypeRow'
        : 'edoubleTypeRow'
    const doublePointSelectId = formId.includes('add')
        ? 'objdoubleType'
        : 'edoubleType'
    const addressTypeSelectId = formId.includes('add')
        ? 'objslaveaddtype'
        : 'eslaveadd'
    const addressDivId = 'structuredBlockAddr'
    const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
    const pointsDivId = 'structuredBlockPonts'
    const unstructuredBlockDivId = 'unstructuredBlock'
    const modbusAddrBlockDivId = 'modbusBlockAddr'
    const modbusAddressId = 'modbusAddress'
    const startBitPointRowId = 'structuredBitMaskingStartPoint'

    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
    const lowerID = formId.includes('add') ? 'objlower' : 'elower'
    const upperID = formId.includes('add') ? 'objupper' : 'eupper'
    const groupSelectId = formId.includes('add') ? 'objgroup' : 'egroup'
    const percID = formId.includes('add') ? 'objpercentage' : 'epercentage'
    const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false

    setMapDefaultInputProperties(formId)
    spanningPercInputChange(formId, deviceName, stype, true)

    if (modbusData !== null) {
        /* Showing modbus Block Address and setting required true */
        $(`#${formId} #${modbusAddrBlockDivId}`).show()

        $(`#${formId} #${modbusAddressId}`).attr('required', true)

        /* Setting modbus description */
        $(`#${descriptionId}`).val(modbusData[3])

        /* Setting Modbus Points as data attribute to points input element */
        $(`#${pointsId}`).attr('data-modbus-points', modbusData[6])

        /* Modbus Holding Register(3) / Input Register(4) */
        if (modbusData[2].toLowerCase().includes('register')) {
            console.log('register data')
            console.log(modbusData)
            //show bitmasking row for modbus registers
            $(`#${formId} #${bitMaskingRowId}`).show()
        } else {
            console.log('coil data')
            console.log(modbusData)
            console.log(modbusData[6])
            /* Coil Status (01) / Input Status (02) */
        }
    } else if (deviceName.includes('AI-') || deviceName.includes('DI-')) {
        let aiOrDiNo = deviceName.split('-')[1].trim()

        let description = null
        description = deviceName.includes('AI-')
            ? `Analog Input ${aiOrDiNo}`
            : `Digital Input ${aiOrDiNo}`

        if (isDoublePoint) {
            let secondDeviceNo = $(`#${doublePointSelectId}`)
                .val()
                .split('-')[1]
                .trim()
            description = `${description} | Digital Input ${secondDeviceNo}`
        }

        /* Setting Analog/Digital description */
        $(`#${descriptionId}`).val(description)
    }
    $(`#${addressTypeSelectId}`).closest('tr').show()
    /* Setting Default 'Structured' Address Type */
    $(`#${addressTypeSelectId}`).val(1).trigger('change')
}

function changeMapModalInputProperties1(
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
    console.log('changeMapModalInputProperties() : Device changed')
    // console.log(
    //     `lowerID ${lowerID}\n upperID ${upperID}\npercID ${percID}\nshortPulseID ${shortPulseID}\nlongPulseID ${longPulseID}\n deviceName ${deviceName}`
    // )
    let stype = +slaveType
    doubleTypeOptionLength = $('#' + doubleTypeInputID + ' > option').length
    deviceSplit = deviceName.split('-')
    $('#' + slaveTypeSelectId + ' option').each(function () {
        // console.log("inside objslavetype option eachh.......................");
        id = +$(this).val() //converting eg ('5') string  to number (5).

        if (
            deviceName.includes('DI') &&
            ((deviceName.includes('-') &&
                doubleTypeOptionLength == 1 &&
                id > 3) ||
                id > 6) //if there ane no di left then hide double point datatype also
        ) {
            $(this).hide()
        } else if (deviceSplit[0] === 'AI' && id < 7) {
            $(this).hide()
        } else {
            if (
                deviceName.includes('DI-') &&
                (slaveType === 4 || slaveType === 5 || slaveType === 6)
            ) {
                if (id === slaveType) {
                    $(this).show()
                } else {
                    $(this).hide()
                }
            } else {
                $(this).show()
            }
        }
    })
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

function setEditModalMapData(res) {
    const formId = 'editMapModalForm'

    let slaveDevice = null,
        modbusData = null
    slaveDevice = res['device']

    if (!slaveDevice.includes('DI') && !slaveDevice.includes('AI')) {
        modbusData = getModbusPointsByRowId('example1', 0, slaveDevice)

        if (
            modbusData[2].toLowerCase().includes('coil') ||
            (res['bit_masking'] == 1 &&
                modbusData[2].toLowerCase().includes('register'))
        ) {
            slaveDevice = 'DI'
        } else {
            slaveDevice = 'AI'
        }
    }

    /* Showing/hiding ASDU types according to device type */
    showIEC104ObjectTypes(+res['slave_type'], slaveDevice, formId)

    $('#eslavedesc').val(res['description'])
    $(`#${formId} #bitMasking`).bootstrapToggle(
        res['bit_masking'] == 1 ? 'on' : 'off'
    )
    $('#eslavetype').val(res['slave_type']).trigger('change')
    $('#eslaveadd').val(res['address_type']).trigger('change')
    if (!res['device'].includes('AI') && !res['device'].includes('DI')) {
        const [startModbusAddress, startBitNo] =
            generateUnstrucuturedRowsForEditModal(res, formId)
        if (res['address_type'] == 1) {
            $(`#${formId} #modbusAddress`).val(startModbusAddress)
            if (res['bit_masking'] == 1) {
                $(`#${formId} #modbusStartBitNo`).val(startBitNo)
            }
        }
    }
    $('#eobjectadd').val(res['object_address'])
    $('#enopoints').val(res['points'])
    $('#elower').val(res['lower_limit'])
    $('#eupper').val(res['upper_limit'])
    $('#egroup').val(res['group_id'])
    $('#eperiodic').val(res['periodic_level'])
    $('#epercentage').val(res['percentage'])
    $('#eshort').val(res['short_time'])
    $('#eobjEventLog').bootstrapToggle(res['event_log'] ? 'on' : 'off')
    $('#elong').val(res['long_time'])
}
function getMapDetails(mapid) {
    const formId = 'editMapModalForm'
    $('#mapid').val(mapid)
    let modbusData = null
    // $('#edoubleTypeRow').hide()
    periodicIntervalList = ['No Periodic', 'Periodic 1']
    $.ajax({
        // url: 'editmap.php?mapid=' + mapid,
        type: 'post',
        dataType: 'json',
        data: { getMappingDetails: mapid },
        success: function (result) {
            // ip1 = JSON.parse(result)
            ip1 = result['map_str']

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
                MODBUS_MAPPED_DATA = result['modbus_mapped_list']
            } else {
                MODBUS_MAPPED_DATA = null
            }

            stypee = +ip1['slave_type']

            devicee = ip1['device']

            /**
             *Changing object address input value and data attribute
             *with last object address inserted incrementing by 1.
             *If not found then default object address will be 3000
             */
            $(`#${formId} #eobjectadd`).val(
                OBJECT_ADDRESS_LIST
                    ? OBJECT_ADDRESS_LIST[OBJECT_ADDRESS_LIST.length - 1] + 1
                    : 3000
            )
            $(`#${formId} #eobjectadd`).attr(
                'data-object-address',
                OBJECT_ADDRESS_LIST
                    ? OBJECT_ADDRESS_LIST[OBJECT_ADDRESS_LIST.length - 1] + 1
                    : 3000
            )
            if (!devicee.includes('DI') && !devicee.includes('AI')) {
                modbusData = getModbusPointsByRowId(
                    'example1',
                    0,
                    devicee.split('-')[0]
                )
            }

            $('#eslavedevice').val(ip1['device'])
            // setMapDefaultInputProperties(formId)
            update104SlaveTypesList(
                stypee,
                devicee,
                'editMapModalForm',
                modbusData
            )

            setEditModalMapData(ip1)

            // update104SlaveTypesList(
            //     stypee,
            //     devicee,
            //     'eslavetype',
            //     'elower',
            //     'eupper',
            //     'epercentage',
            //     'eshort',
            //     'elong',
            //     'enopoints',
            //     'edoubleTypeRow',
            //     'edoubleType'
            // )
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
    let modbusData = false
    $(`#${tableId}`)
        .DataTable()
        .rows()
        .every(function (rowIdx, tableLoop, rowLoop) {
            const d = this.data()
            if (+rowid === +d[columnId]) {
                modbusData = d
            }
        })

    if (modbusData) {
        modbusData[4] = modbusData[4].toLowerCase().includes('float')
            ? +modbusData[6] * 2
            : modbusData[6]
    }
    return modbusData
}

function getModbusPointsByRowId1(tableId, columnId, rowid) {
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
    const formId = pointsID.toLowerCase().includes('obj')
        ? 'addMapModalForm'
        : 'editMapModalForm'
    const addressTypeSelectId = formId.includes('add')
        ? 'objslaveaddtype'
        : 'eslaveadd'
    const addressTypeId = formId.includes('add')
        ? 'doubleTypeRow'
        : 'eobjectadd'
    const doublePointRowId = formId.includes('add')
        ? 'doubleTypeRow'
        : 'edoubleTypeRow'
    const doublePointSelectId = formId.includes('add')
        ? 'objdoubleType'
        : 'edoubleType'
    const selectedDevice = getSelected104SlaveDevice(formId)
    const unstructuredBlockDivId = 'unstructuredBlock'
    const lowerID = formId.includes('add') ? 'objlower' : 'elower'
    const upperID = formId.includes('add') ? 'objupper' : 'eupper'
    const percID = formId.includes('add') ? 'objpercentage' : 'epercentage'

    $(`#${addressTypeSelectId}`).val(0).trigger('change')
    // clearAllMappings(formId)
    // setAllowedIEC104Points(formId)

    console.log('getSLaveType() Slave type changed')

    if (
        selectedDevice.includes('DI-') &&
        (typee === '4' || typee === '5' || typee === '6')
    ) {
        $(slaveTypeInputID).prop('required', true)
        $(slaveTypeInputID + ' option').each(function () {
            if ($(this).val() === selectedDevice) {
                $(this).hide()
            } else {
                $(this).show()
            }
        })
        $(slaveTypeRowID).show()
    } else {
        $(slaveTypeInputID).prop('required', false)
        $(slaveTypeInputID).val('')
        $(slaveTypeRowID).hide()
    }
    spanningPercInputChange(formId, selectedDevice, typee)

    // console.log('Modbus double point')
    // console.log(modbusPoints)
    // console.log(selectedRowId)
    // console.log(maxPointsAllowed)
    // $(pointsID).val(maxPointsAllowed)
    // $(pointsID).attr('max', maxPointsAllowed)
}

function spanningPercInputChange(
    formId,
    deviceName,
    stype,
    onDeviceChange = false
) {
    const lowerID = formId.includes('add') ? 'objlower' : 'elower'
    const upperID = formId.includes('add') ? 'objupper' : 'eupper'
    const percID = formId.includes('add') ? 'objpercentage' : 'epercentage'
    const groupSelectId = formId.includes('add') ? 'objgroup' : 'egroup'
    const slaveTypeSelectId = formId.includes('add')
        ? 'objslavetype'
        : 'eslavetype'

    stype = +stype
    if (deviceName.includes('DI') || (stype > 0 && stype < 7)) {
        $('#' + lowerID).prop('readonly', true)
        $('#' + upperID).prop('readonly', true)
        $('#' + percID).prop('readonly', true)

        // $('#' + shortPulseID).prop('readonly', true)
        // $('#' + longPulseID).prop('readonly', true)

        //update value only while adding map
        if (!lowerID.includes('elower')) {
            $('#' + lowerID).val('0')
            $('#' + upperID).val('0')
            $('#' + percID).val('0')
            // $('#' + shortPulseID).val('3000')
            // $('#' + longPulseID).val('5000')
        }

        if (onDeviceChange) {
            /* Setting Single Point without time tag Type Default*/
            $(`#${formId} #${slaveTypeSelectId}`).val(1).trigger('change')
        }

        /* Setting Group Interrogation to  Default '2'*/
        $(`#${formId} #${groupSelectId}`).val(2).trigger('change')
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

        if (onDeviceChange) {
            /* Setting Measured Float Value without time tag Type Default*/
            $(`#${formId} #${slaveTypeSelectId}`).val(10).trigger('change')
        }

        /* Setting Group Interrogation to  Default '3'*/
        $(`#${formId} #${groupSelectId}`).val(3).trigger('change')

        // $('#' + shortPulseID).prop('readonly', false)
        // $('#' + longPulseID).prop('readonly', false)
    }
}
function validateUnstructuredAddress() {
    const formId = $(this).closest('form').prop('id')
    const id = $(this).prop('id')
    const rowid = +$(this).closest('div[data-row-id]').attr('data-row-id')
    const slaveType = getSelected104SlaveType(formId)
    let doublePointVal = null

    let addr = +$(this).val()
    let point = 0

    /* Modbus Point 1 (Double Point 0/ Other ASDUs) */
    if (id.includes('p0')) {
        point = 0
        doublePointVal = +$(this)
            .closest('div[data-row-id]')
            .find(':input:eq(1)')
            .val()
    } else if (id.includes('p1')) {
        /* Modbus Point 2 (Double Point 1) */
        point = 1
        doublePointVal = +$(this)
            .closest('div[data-row-id]')
            .find(':input:eq(0)')
            .val()
    } else if (id.includes('iec104')) {
        /* Modbus Address */
        if (slaveType >= 4 && slaveType <= 6) {
            point = 2
        } else {
            point = 1
        }
    } else {
        console.err('Wrong input detected')
        return
    }
    console.log('Address changed for point ' + point)

    let res = getNextAddress(formId, point, doublePointVal, rowid, true, addr)
    if (res === addr) {
        return
    }

    console.log(`Input value changed from ${addr} to ${res}`)
    $(this).val(res)
    $(this).focus()
}
$(function () {
    $('#doubleTypeRow').hide() //disabling Double-point selection on first page load for"Add Map"
    $('#edoubleTypeRow').hide() //disabling Double-point selection on first page load for"edit Map"

    //update A dd map dropdown list showing unmapped devices,AI/DI, modbus
    $('#addMapButton').on('click', function () {
        clearAllMappings('addMapModalForm')
        $(`#addMapModalForm #addModbusIEC104AddrBtn`).show()
        $(`#addMapModalForm #unstructuredBlock`).hide()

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
            $(`#addMapModalForm #objadd`).val(
                addrList.length ? addrList[addrList.length - 1] + 1 : 3000
            )
            $(`#addMapModalForm #objadd`).attr(
                'data-object-address',
                addrList.length ? addrList[addrList.length - 1] + 1 : 3000
            )
        })

        getUnmappedDeviceList(result => {
            console.log(result)
            $('#objslavedevice').empty() //clearing previous device list

            selectOption = new Option('Select', '', true, false)
            $('#objslavedevice').append(selectOption)

            //adding updated unmapped list
            result.forEach(function (value, index, array) {
                const opttxt = value
                const optVal =
                    value.toLowerCase().includes('ai-') ||
                    value.toLowerCase().includes('di-')
                        ? value
                        : value.split('-')[0]

                // const optVal = value.split('-')[0] //original here option value will contain only 'AI' or 'DI' instead of 'AI-1' or 'DI-2'
                newOption = new Option(opttxt, optVal, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user
                $('#objslavedevice').append(newOption)
            })
            updateSecondDIDropdown('objdoubleType', result)
        })
    })

    //on slave device change for add map
    $('#objslavedevice').on('change', function () {
        $('#objslavetype').val('')
        var add_deviceName = this.value
        var stype = ''
        const formId = $(this).closest('form').attr('id')

        console.log('objslavedevice on change')
        clearAllMappings(formId)
        if (!add_deviceName.includes('DI') && !add_deviceName.includes('AI')) {
            getRowIdMappedList(add_deviceName, result => {
                /* Setting selected modbus Device Mapped list */
                if (result.length != 0) {
                    MODBUS_MAPPED_DATA = result
                }

                modbusData = getModbusPointsByRowId(
                    'example1',
                    0,
                    add_deviceName.split('-')[0]
                )
                update104SlaveTypesList(
                    stype,
                    add_deviceName,
                    formId,
                    modbusData
                )
            })
        } else {
            update104SlaveTypesList(stype, add_deviceName, formId)
        }
        /* Old Code */
        // update104SlaveTypesList1(
        //     '',
        //     add_deviceName,
        //     'objslavetype',
        //     'objlower',
        //     'objupper',
        //     'objpercentage',
        //     'objshort',
        //     'objlong',
        //     'objpoint',
        //     'doubleTypeRow',
        //     'objdoubleType'
        // )
        /* Old Code Ends*/

        // console.log(add_deviceName)
    })

    /**
     * Bitmasking on change event handler
     * For Modbus Register address (03|04) show/hides Single point and double point iec104 tags
     */
    $('form #bitMasking').on('change', function () {
        const val = $(this).closest('div').hasClass('off') ? 'off' : 'on'
        const formId = $(this).closest('form').attr('id')
        const slaveTypeSelectId = formId.includes('add')
            ? 'objslavetype'
            : 'eslavetype'
        const addressTypeId = formId.includes('add')
            ? 'objslaveaddtype'
            : 'eslaveadd'
        const groupSelectId = formId.includes('add') ? 'objgroup' : 'egroup'
        const addressDivId = 'structuredBlockAddr'
        const modbusAddrBlockDivId = 'modbusBlockAddr'
        const deviceName = getSelected104SlaveDevice(formId)
        let modbusData = null
        const bitMaskingBitNoDivId = 'unstructuredBitMaskingStartPoint'
        const bitMaskingBitId = 'modbusStartBitNo'

        /**
         *Skipping if by change bitMasking change event occurs
         *and selected device is of type Analog Input, Digital Input
         *or Coil Status
         */
        if (
            !deviceName ||
            deviceName.includes('AI-') ||
            deviceName.includes('DI-') ||
            getModbusPointsByRowId('example1', 0, deviceName)[2]
                .toLowerCase()
                .includes('coil')
        ) {
            return
        }

        clearAllMappings(formId)
        $(`#${addressTypeId}`).val(1).trigger('change')

        if (val === 'on') {
            /* Adding required attribute from startbit no */
            $(`#${formId} #modbusStartBitNo`).attr('required', true)

            console.log('BitMasking On')
            /* If Bit masking is enabled then show only single and double point tags */
            showIEC104ObjectTypes('', 'DI', formId)

            /* Setting Single Point without time tag Type */
            $(`#${slaveTypeSelectId}`).val('1').trigger('change')
            // $(`#${addressTypeId}`).val(0).trigger('change')
            // $(`#${addressTypeId}`).closest('tr').hide()

            /* Setting Group Interrogation to '2'*/
            $(`#${formId} #${groupSelectId}`).val(2).trigger('change')
            // $(`#${formId} #${addressDivId}`).show() //showing address field
            // $(`#${formId} #${modbusAddrBlockDivId}`).show() //showing modbus field
        } else {
            /* Removing  required attribute from startbit no */
            $(`#${formId} #modbusStartBitNo`).attr('required', true)
            console.log('BitMasking Off')
            /* If Bit masking is disable then hide single and double point tags */
            showIEC104ObjectTypes('', 'AI', formId)
            /* Setting Measured Float Value without time tag Type */
            $(`#${formId} #${slaveTypeSelectId}`).val(10).trigger('change')
            // $(`#${addressTypeId}`).val(1).trigger('change')
            // $(`#${addressTypeId}`).closest('tr').show()

            /* Setting Group Interrogation to '3'*/
            $(`#${groupSelectId}`).val(3).trigger('change')
            // $(`#${formId} #${modbusAddrBlockDivId}`).hide() //hiding modbus field
        }

        console.log('Address type : ' + $(`#${addressTypeId}`).val())
    })

    /**
     *  Double type on change event
     * */
    $('#objdoubleType,#edoubleType').on('change', function (e) {
        const di2Point = $(this).val()
        const formId = $(this).closest('form').prop('id')
        const di1Point = getSelected104SlaveDevice(formId)
        const descriptionId = formId.includes('add')
            ? 'objslavedesc'
            : 'eslavedesc'
        if (!di2Point) {
            return
        }

        const pointNo1 = di1Point.split('-')[1]
        const pointNo2 = di2Point.split('-')[1]
        $(`#${descriptionId}`).val(
            ` Digital Input ${pointNo1} | Digital Input ${pointNo2}`
        )
    })

    /**
     * Address Type On Change Event
     * Show/Hide Structured/Unstructed address & points input field
     */
    $('#objslaveaddtype,#eslaveadd').on('change', function () {
        const formId = $(this).closest('form').attr('id')
        const addressTypeVal = this.value
        const addressDivId = 'structuredBlockAddr'
        const pointsDivId = 'structuredBlockPonts'
        const unstructuredBlockDivId = 'unstructuredBlock'
        const slaveTypeSelectId = formId.includes('add')
            ? 'objslavetype'
            : 'eslavetype'
        const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
        const bitMaskingBitNoDivId = 'structuredBitMaskingStartPoint'
        const bitMaskingBitId = 'modbusStartBitNo'
        const modbusAddrBlockDivId = 'modbusBlockAddr'
        const modbusAddressId = 'modbusAddress'
        const bitMaskingAvailable = isBitMaskingEnabled(formId)

        const modbusPoints = $(`#${pointsId}`).data('modbus-points')
        const slaveType = $(`#${slaveTypeSelectId}`).val()
        const slaveDevice = getSelected104SlaveDevice(formId)

        if (slaveDevice.includes('AI-') || slaveDevice.includes('DI-')) {
            console.log(
                `slave device ${slaveDevice} detected on address type changed.`
            )
            return
        }
        clearAllMappings(formId)
        setAllowedIEC104Points(formId)

        $(`#${formId} #${modbusAddrBlockDivId}`).show()
        $(`#${formId} #${modbusAddressId}`).attr('required', true)

        $(`#${formId} #addModbusIEC104AddrBtn`).show()
        $(`#${formId} #${bitMaskingBitNoDivId}`).hide()
        /* For 'Structured' Address type, show object address & no. of points field. Hide 'Unstructured' block*/
        if (addressTypeVal == 1) {
            if (bitMaskingAvailable) {
                $(`#${formId} #${bitMaskingBitNoDivId}`).show()
                $(`#${formId} #${bitMaskingBitId}`).attr('required', true)
            } else {
                $(`#${formId} #${bitMaskingBitNoDivId}`).hide()
                $(`#${formId} #${bitMaskingBitId}`).attr('required', false)
            }

            $(`#${formId} #${addressDivId}`).show()
            $(`#${formId} #${pointsDivId}`).show()
            $(`#${formId} #${unstructuredBlockDivId}`).hide()
        } else {
            if (bitMaskingAvailable) {
                $(`#${formId} #${bitMaskingBitNoDivId}`).hide()
                $(`#${formId} #${bitMaskingBitId}`).attr('required', false)
            } else {
                $(`#${formId} #${modbusAddrBlockDivId}`).hide()
                $(`#${formId} #${modbusAddressId}`).attr('required', false)
            }
            /* For 'Unstructured' Address type show modbus address type. Hide object address and no. of points*/
            $(`#${formId} #${addressDivId}`).hide()
            $(`#${formId} #${pointsDivId}`).hide()
            $(`#${formId} #${unstructuredBlockDivId}`).show()

            // if (formId.includes('add')) {
            appendMappingAddressElement(formId)
            // }
        }
    })

    /**
     *   Unstructured address input on change event.
     * On change event for modbus point 1(All ASDU /Double Point 0 ) input
     * On change event for modbus point 2(Double Point 1) input
     * On change event for iec104 object address input
     * */
    $(document).on(
        'focusout',
        'form #modbusIEC104AddrMapDiv div[data-row-id] input',
        validateUnstructuredAddress
    )

    /**
     * On modbus address textbox leave event
     * Checks modbus address inserted is valid or not.
     * Replaces with new modbus address if not valid
     **/
    $('form #modbusAddress').on('focusout', function (e) {
        console.log('modbus address chaged')
        const ele = e.target
        console.log($(ele).closest('form'))
        const formId = $(ele).closest('form').attr('id')
        const modbusAddr = +$(ele).val()
        const addressType = getSelectedAddressType(formId)
        const bitMaskingBitNoDivId = 'structuredBitMaskingStartPoint'
        const bitMaskingBitId = 'modbusStartBitNo'
        const selectedDevice = getSelected104SlaveDevice(formId)

        clearAllMappings(formId)
        setAllowedIEC104Points(formId, modbusAddr)
        if (addressType == 0) {
            appendMappingAddressElement(formId)
        }

        // if (addressType == 1) {
        //     const [startingBitNo, bitCount] =
        //         getModbusLastBitPointAndRemainingPoints(
        //             formId,
        //             selectedDevice,
        //             modbusAddr
        //         )

        //     if (bitCount == 0) {
        //         console.error('Bit Count is 0 for modbus address ' + modbusAddr)
        //     } else {
        //         $(`#${formId} #${bitMaskingId}`).val(startingBitNo)
        //     }
        // }
    })

    /**
     * On starting bitno textbox leave event.
     * Checks bit no inserted is valid or not.
     * Replaces with new bit no if not valid.
     * This event will only trigger when bitMasking is enabled, address type is structured
     **/
    $('form #modbusStartBitNo').on('focusout', function (e) {
        console.log('modbus Bit changed')
        const ele = e.target
        console.log($(ele).closest('form'))
        const formId = $(ele).closest('form').attr('id')
        const checkBitNo = $(ele).val() ? +$(ele).val() : -5
        const addressType = getSelectedAddressType(formId)
        const bitMaskingBitNoDivId = 'structuredBitMaskingStartPoint'
        const bitMaskingBitId = 'modbusStartBitNo'
        const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
        const selectedDevice = getSelected104SlaveDevice(formId)
        const bitMaskingEnabled = isBitMaskingEnabled(formId)
        const modbusAddr = $(`#${formId} #modbusAddress`).val()
        const slaveType = getSelected104SlaveType(formId)
        const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false

        if (!bitMaskingEnabled && addressType != 1) {
            console.error(
                'Bit MAsking is not enabled and address type is not structured'
            )
            return
        }

        /* Checking for bit no and no. of points defined are in sequence */
        let [newBitNo, bitCount] = getModbusLastBitPointAndRemainingPoints(
            formId,
            selectedDevice,
            modbusAddr,
            checkBitNo
        )

        if (isDoublePoint) {
            bitCount = Math.floor(bitCount / 2)
        }

        $(`#${pointsId}`).attr('max', bitCount)
        $(`#${pointsId}`).val(bitCount)

        if (newBitNo === checkBitNo) {
            return
        }

        console.log(`Bit No changed from ${checkBitNo} to ${newBitNo}`)

        $(ele).val(newBitNo)

        $(ele).focus()

        // if (addressType == 1) {
        //     const [startingBitNo, bitCount] =
        //         getModbusLastBitPointAndRemainingPoints(
        //             formId,
        //             selectedDevice,
        //             modbusAddr
        //         )

        //     if (bitCount == 0) {
        //         console.error('Bit Count is 0 for modbus address ' + modbusAddr)
        //     } else {
        //         $(`#${formId} #${bitMaskingId}`).val(startingBitNo)
        //     }
        // }
    })

    /**
     * On starting object address textbox leave event.
     * Checks object address inserted is valid or not.
     * Replaces with new object address if not valid.
     * This event will only trigger when address type is structured
     **/
    $('#objadd,#eobjectadd').on('focusout', function (e) {
        console.log('Object Address Input Textbox Left')
        const ele = e.target
        const formId = $(ele).closest('form').attr('id')
        const checkObjAddr = +$(ele).val()
        const addressType = getSelectedAddressType(formId)
        // const bitMaskingBitNoDivId = 'structuredBitMaskingStartPoint'
        // const bitMaskingBitId = 'modbusStartBitNo'
        // const bitMaskingEnabled = isBitMaskingEnabled(formId)
        // const modbusAddr = $(`#${formId} #modbusAddress`).val()
        const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
        const objectAddressId = formId.includes('add') ? 'objadd' : 'eobjectadd'
        const selectedDevice = getSelected104SlaveDevice(formId)
        const slaveType = getSelected104SlaveType(formId)

        if (addressType == 0) {
            console.error(
                'On object address value changed address type is not structured'
            )
            return
        }

        /* Checking for Object Address and its range defined are in sequence and not mapped */
        let newObjectAddr = getLastObjectAddress(formId, checkObjAddr)

        if (newObjectAddr === checkObjAddr) {
            return
        }
        $(ele).val(newObjectAddr)
        $(ele).focus()

        // if (addressType == 1) {
        //     const [startingBitNo, bitCount] =
        //         getModbusLastBitPointAndRemainingPoints(
        //             formId,
        //             selectedDevice,
        //             modbusAddr
        //         )

        //     if (bitCount == 0) {
        //         console.error('Bit Count is 0 for modbus address ' + modbusAddr)
        //     } else {
        //         $(`#${formId} #${bitMaskingId}`).val(startingBitNo)
        //     }
        // }
    })

    // disabling page reload onform submit and add mapping details
    $('#addMapModalForm').on('submit', function (event) {
        event.preventDefault()

        const formId = 'addMapModalForm'
        let eventLogKeyPresent = false
        let bitMaskingKeyPresent = false
        var formValues = $('#addMapModalForm').serializeArray()
        const slaveType = getSelected104SlaveType(formId)
        const isDoublePoint = slaveType >= 4 && slaveType <= 6 ? true : false
        const addressType = getSelectedAddressType(formId)
        let unstructuredRowCount = null
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxMapCall',
            value: 'add',
        })

        console.log(
            $('#addMapModalForm input[name="event_log"]').prop('checked')
        )

        if (addressType == 0) {
            unstructuredRowCount = getUnstructuredRowCount(formId)
        }

        for (const key in formValues) {
            if (formValues[key].name.includes('event_log')) {
                formValues[key].value = formValues[key].value === 'on' ? 1 : 0
                eventLogKeyPresent = true
            } else if (formValues[key].name.includes('bitMasking')) {
                formValues[key].value = formValues[key].value === 'on' ? 1 : 0
                isbitMasking = true
            } else if (
                formValues[key].name.includes('objpoint') &&
                addressType == 0
            ) {
                formValues[key].value = unstructuredRowCount
                isbitMasking = true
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
        if (!bitMaskingKeyPresent) {
            formValues.push({
                name: 'bitMasking',
                value: $('#addMapModalForm input[name="bitMasking"]').prop(
                    'checked'
                )
                    ? 1
                    : 0,
            })
        }

        console.log(formValues)
        // return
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

    // $('form #modbusIEC104AddrMapDiv div[data-row-id] input').on('focusout',validateUnstructuredAddress)

    // disabling page reload onform submit and updates mapping details
    $('#editMapModalForm').on('submit', function (event) {
        event.preventDefault()
        const formId = 'editMapModalForm'
        let eventLogKeyPresent = false
        let bitMaskingKeyPresent = false
        const addressType = getSelectedAddressType(formId)
        let unstructuredRowCount = null

        if (addressType == 0) {
            unstructuredRowCount = getUnstructuredRowCount(formId)
        }

        var formValues = $('#editMapModalForm').serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxMapCall',
            value: 'edit',
        })

        for (const key in formValues) {
            if (formValues[key].name.includes('event_log')) {
                console.log(formValues[key].value)
                formValues[key].value = formValues[key].value === 'on' ? 1 : 0
                eventLogKeyPresent = true
            } else if (formValues[key].name.includes('bitMasking')) {
                formValues[key].value = formValues[key].value === 'on' ? 1 : 0
                isbitMasking = true
            } else if (
                formValues[key].name.includes('objpoint') &&
                addressType == 0
            ) {
                formValues[key].value = unstructuredRowCount
                isbitMasking = true
            }
        }

        //for submitting without changing event log switch
        if (!eventLogKeyPresent) {
            formValues.push({
                name: 'event_log',
                value: $(`#${formId} input[name="event_log"]`).prop('checked')
                    ? 1
                    : 0,
            })
        }
        if (!bitMaskingKeyPresent) {
            formValues.push({
                name: 'bitMasking',
                value: $(`#${formId} input[name="bitMasking"]`).prop('checked')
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
                        'formId',
                        'iec104SlaveMappingTable',
                        'example3',
                        data
                    )
                    $(`#${event.target.id}`).closest('.modal').modal('hide')
                }
            },
        })
    })
})

/* Map Section ends */

function closed() {
    window.location.href = 'profile.php'
}
