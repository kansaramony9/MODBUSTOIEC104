function formSerialize(formElements) {
    formVal = {}
    Object.keys(formElements).map(id => {
        if (!isEmptyOrSpaces(formElements[id].name)) {
            formVal[formElements[id].name] =
                formElements[id].type === 'checkbox'
                    ? formElements[id].checked
                    : formElements[id].value
        }
    })
    return formVal
}

function multipleSelectOption(selectId, selectValues) {
    console.log(selectValues)
    $('#' + selectId + ' option').each(function (e) {

        
        console.log(selectValues.includes(""+$(this).val()))
        selectValues.includes(""+$(this).val())
            ? $(this).attr('selected', true).trigger('change')
            : $(this).attr('selected', false).trigger('change')
    })
}
function updateDropdown(dropdownId, result, deviceName = '') {
    selectOption = new Option('Select', '', true, false)
    $('#' + dropdownId).empty() //clearing previous device list

    $('#' + dropdownId)
        .append(selectOption)
        .trigger('change')

    Object.keys(result).map(function (value, index, array) {
        console.log(result[value])
        newOption = new Option(result[value], value, false, false) //creates new option 1st arg= value for option, 2nd arg v= value to show on dropdown to user

        $('#' + dropdownId)
            .append(newOption)
            .trigger('change')

    })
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
    tbody.children().length === 0 ?
        $('#' + id).DataTable({
            data: []
        }) :
        $('#' + id).DataTable({})
}

//clears form input values on modal hide or form submit for multiple modal selectors
$('#modelAddModal, #modelEditModal,#modelModbusAddModal, #modelModbusEditModal').on(
    'hidden.bs.modal',
    function (data) {
        $(this).find('form')[0].reset() // finds form element from modal and resets
    }
)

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

    //adding datatable property 
    setDatatableProperty('modelTable')
    setDatatableProperty('modelModbusConfigTable')
    setDatatableProperty('modbusStrTable')

})

//#region  Model Details 

//retrieves model details info
function getModelInfo(rwid) {

    console.log(rwid)
    //ajax call to get model details
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: {
            getModelDetails: rwid,
        },
        success: function (result) {
            console.log(result)

            //assigning values to input elements 
            $('#emName').val(result['name'])
            $('#editModelid').val(rwid)

            //onFunctionTypeChange('eftype', 'edtype', 'ellimit', 'eulimit')
        },
    })
}

$(function () {


    // disabling page reload onform submit and adds model
    $('#addModelModalForm').on('submit', function (event) {
        event.preventDefault()

        //retrieves form value
        var formValues = $(this).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxModelCall',
            value: 'add',
        })

        //ajax call to add model
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues,
            success: function (data) {
                console.log(data)
                if (data === 'fail') {
                    alert('Could not add model device.')
                } else {
                    //reloads table
                    refreshTable(
                        'modelAddModal',
                        'modelTableHTMLLocation',
                        'modelTable',
                        data
                    )
                }
            },
        })
    })


    // disabling page reload onform submit and updates modbus device
    $('#editModelModalForm').on('submit', function (event) {
        event.preventDefault()




        var formValues = $(this).serializeArray()

        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxModelCall',
            value: 'edit',
        })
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
                } else {
                    refreshTable(
                        'modelEditModal',
                        'modelTableHTMLLocation',
                        'modelTable',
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

   
})

function deleteModel(rowid) {


    

    
    //ajax call to delete modbus device
    $.ajax({
        //dataType: "json", /* enable this to get json */
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxModelCall: 'delete',
            rowid: rowid,
        },
        success: function (data) {
            console.log(data)

            if (data === 'fail') {
                alert('Could not delete modbus device.')
            } else {
                jsonData = JSON.parse(data)

                //reloads table
                refreshTable(
                    '',
                    'modelTableHTMLLocation',
                    'modelTable',
                    jsonData['Model_Table']
                )

                refreshTable(
                    '',
                    'modelModbusTableHTMLLocation',
                    'modelModbusConfigTable',
                    jsonData['ModelModbus_Table']
                )

                refreshTable(
                    '',
                    'modbusStrTableHTMLLocation',
                    'modbusStrTable',
                    jsonData['ModbusStr_Table']
                )
            }
        },
    })
}
//#endregion Model Details Section Ends

//#region Model Modbus Details

//retrieves model modbus details info
function getModelModbusInfo(rwid) {

    console.log(rwid)
    //ajax call to get model details
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: {
            getModelModbusDetails: rwid,
        },
        success: function (result) {
            console.log(result)

            //assigning values to input elements 
            $('#editModelModbusid').val(result['id'])
            $('#emmModelNo').val(result['model_details_id'])
            $('#emmftype').val(result['function_code'])
            $('#emmdtype').val(result['data_format'])
            $('#emmsadd').val(result['sadd'])
            $('#emmpoints').val(result['points'])
            multipleSelectOption('emmPtype', result["parameter_type"].split(","))


            //onFunctionTypeChange('eftype', 'edtype', 'ellimit', 'eulimit')
        },
    })
}



$(function () {

    $('#modelModbusAddModal').on('show.bs.modal', function (event) {
        $.ajax({
            type: 'post',
            data: {
                getAllModels: '1',
            },
            success: function (result) {
                // console.log(result)
                result = JSON.parse(result) //converting to array

                let opts = {}
                for (const [key, value] of Object.entries(result)) {

                    console.log(value.name)

                    opts[key] = value.name
                }
                console.log(opts)
                updateDropdown("mmModelNo", opts)
            },
        })
    })

    // disabling page reload onform submit and adds model
    $('#addModelModbusModalForm').on('submit', function (event) {
        event.preventDefault()

        //retrieves form value
        var formValues = $(this).serializeArray()

        //to differentiate ajax call for php
        
        formValues = formValues.filter(m => m["name"] !== "parameter_type" );

        formValues.push({
            name: 'parameter_type',
            value: $('#mmPtype').select2('val').join(),
        })
        
        formValues.push({
            name: 'ajaxModelModbusCall',
            value: 'add',
        })

        console.log(formValues)


        //ajax call to add model
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues,
            success: function (data) {
                console.log(data)
                if (data === 'fail') {
                    alert('Could not add modbus info for current model.')
                } else {
                    //reloads table
                    refreshTable(
                        'modelModbusAddModal',
                        'modelModbusTableHTMLLocation',
                        'modelModbusConfigTable',
                        data
                    )
                }
            },
        })
    })


    // disabling page reload onform submit and updates modbus device
    $('#editModelModbusModalForm').on('submit', function (event) {
        event.preventDefault()


        var formValues = $(this).serializeArray()

        formValues = formValues.filter(m => m["name"] !== "parameter_type" );

        formValues.push({
            name: 'parameter_type',
            value: $('#emmPtype').select2('val').join(),
        })
      
        formValues.push({
            name: 'ajaxModelModbusCall',
            value: 'edit',
        })

        
        console.log(formValues)
        //ajax call to update modbus device info.(since url is not defined it is handled on the same php)
        $.ajax({
            //dataType: "json", /* enable this to get json */
            type: 'post',
            data: formValues, //$("#editModbusModalForm").serialize(), //form serialize will send all the data to the server side in json formate, so there is no need to send data seperately.
            success: function (data) {
                // let html = JSON.parse(data)
                if (data === 'fail') {
                    alert(`Could not update model modbus configuration.`)
                } else {

                    jsonData = JSON.parse(data)

                    refreshTable(
                        'modelModbusEditModal',
                        'modelModbusTableHTMLLocation',
                        'modelModbusConfigTable',
                        jsonData['ModelModbus_Table']
                    )

                    refreshTable(
                        '',
                        'modbusStrTableHTMLLocation',
                        'modbusStrTable',
                        jsonData['ModbusStr_Table']
                    )
                    alert("Updated")
                }
            },
        })
    })

    
})

function deleteModelModbus(rowid) {


    console.log(rowid)
    //ajax call to delete modbus device
    $.ajax({
        //dataType: "json", /* enable this to get json */
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxModelModbusCall: 'delete',
            rowid: rowid,
        },
        success: function (data) {
            console.log(data)

            if (data === 'fail') {
                alert('Could not delete modbus device.')
            } else {
                jsonData = JSON.parse(data)

                //reloads table
                refreshTable(
                    '',
                    'modelModbusTableHTMLLocation',
                    'modelModbusConfigTable',
                    jsonData['ModelModbus_Table']
                )

                refreshTable(
                    '',
                    'modbusStrTableHTMLLocation',
                    'modbusStrTable',
                    jsonData['ModbusStr_Table']
                )
            }
        },
    })
}
//#endregion Model Modbus Details ends

//#region  Modbus string section

function deleteModbusStr(rowid) {


    console.log(rowid)

    //ajax call to delete modbus device
    $.ajax({
        //dataType: "json", /* enable this to get json */
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxSlaveConfigCall: 'delete',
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
//#endregion Modbus string section ends