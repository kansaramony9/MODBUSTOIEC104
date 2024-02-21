$(function () {
    //get modbus master configuration details
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: { ajaxCall: 'getModbusMasterConfiguration' },
        success: function (result) {
            console.log(result)
            if (result !== 'fail') {
                /* Setting Modbus Serial 1 Setting */
                $('#serial_port_1').val(result['1']['serial_port'])
                $('#baudrate_1').val(result['1']['baudrate'])
                $('#databits_1').val(result['1']['databits'])
                $('#stopbits_1').val(result['1']['stopbits'])
                $('#parity_1').val(result['1']['parity'])

                /* Setting Modbus Serial 2 Setting */
                $('#serial_port_2').val(result['2']['serial_port'])
                $('#baudrate_2').val(result['2']['baudrate'])
                $('#databits_2').val(result['2']['databits'])
                $('#stopbits_2').val(result['2']['stopbits'])
                $('#parity_2').val(result['2']['parity'])

                /* Setting Modbus Serial 3 Setting */
                $('#serial_port_3').val(result['3']['serial_port'])
                $('#baudrate_3').val(result['3']['baudrate'])
                $('#databits_3').val(result['3']['databits'])
                $('#stopbits_3').val(result['3']['stopbits'])
                $('#parity_3').val(result['3']['parity'])

                /* Setting Modbus Serial 4 Setting */
                $('#serial_port_4').val(result['4']['serial_port'])
                $('#baudrate_4').val(result['4']['baudrate'])
                $('#databits_4').val(result['4']['databits'])
                $('#stopbits_4').val(result['4']['stopbits'])
                $('#parity_4').val(result['4']['parity'])
                // $('#ip').val(result['ip'])
                // $('#port').val(result['port'])

                // result['parity'] === '0' ? $('#parity').val('none') : null
            } else {
                alert('Could not get configuration details')
            }
        },
    })

    $(
        // '#modbusMasterRTU1ConfigForm,#modbusMasterRTU2ConfigForm,#modbusMasterRTU3ConfigForm,#modbusMasterRTU4ConfigForm'
        'form'
    ).on('click', 'button.btn-success', function (event) {
        event.preventDefault()
        formId = $(this).closest('form').attr('id')
        // formId = $('form').attr('id')
        var formValues = $('#' + formId).serializeArray()
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCall',
            value: 'editRTU',
        })
        console.log(formId)
        console.log(formValues)

        //ajax call to update modbus rtu configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            dataType: 'json',
            type: 'post',
            data: formValues,
            success: function (result) {
                if (result !== 'fail') {
                    $('#baudrate').val(result['baudrate'])
                    // $('#databits').val(result['databit'])
                    // $('#stopbit').val(result['stopbit'])
                    // $('#parity').val(result['ip4'])

                    // description = $('#description').val()
                    // baudrate = $('#baudrate').val()
                    // databit = $('#databit').val()
                    // stopbit = $('#stopbit').val()
                    // parity = $('#parity').val()
                    // aldc = $('#aldc').val()

                    alert('updated')
                } else {
                    alert('Could not update configuration')
                }
            },
        })
    })

    // disabling page reload onform submit and updates modbus master configuration
    $('#modbusMasterRTUConfigForm11').on('submit', function (event) {
        event.preventDefault()
        var formValues = $('#modbusMasterRTUConfigForm').serializeArray()
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCall',
            value: 'editRTU',
        })

        console.log(formValues)

        //ajax call to update modbus rtu configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            dataType: 'json',
            type: 'post',
            data: formValues,
            success: function (result) {
                if (result !== 'fail') {
                    $('#baudrate').val(result['baudrate'])
                    // $('#databits').val(result['databit'])
                    // $('#stopbit').val(result['stopbit'])
                    // $('#parity').val(result['ip4'])

                    // description = $('#description').val()
                    // baudrate = $('#baudrate').val()
                    // databit = $('#databit').val()
                    // stopbit = $('#stopbit').val()
                    // parity = $('#parity').val()
                    // aldc = $('#aldc').val()

                    alert('updated')
                } else {
                    alert('Could not update configuration')
                }
            },
        })
    })
})
