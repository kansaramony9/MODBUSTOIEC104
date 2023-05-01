$(function () {
    //get modbus master configuration details
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: { ajaxCall: 'getModbusMasterConfiguration' },
        success: function (result) {
            console.log(result)
            if (result !== 'fail') {
                $('#connection_type1').val(result['1']['connection_type'])
                $('#serial_port1').val(result['1']['serial_port'])
                $('#baudrate1').val(result['1']['baudrate'])
                $('#databits1').val(result['1']['databits'])
                $('#stopbits1').val(result['1']['stopbits'])
                $('#parity1').val(result['1']['parity'])

                $('#connection_type2').val(result['2']['connection_type'])
                $('#serial_port2').val(result['2']['serial_port'])
                $('#baudrate2').val(result['2']['baudrate'])
                $('#databits2').val(result['2']['databits'])
                $('#stopbits2').val(result['2']['stopbits'])
                $('#parity2').val(result['2']['parity'])

                // $('#ip').val(result['ip'])
                // $('#port').val(result['port'])

                // result['parity'] === '0' ? $('#parity').val('none') : null
            } else {
                alert('Could not get configuration details')
            }
        },
    })
    // disabling page reload onform submit and updates modbus master configuration
    $('#modbusMasterRTUConfigForm').on('submit', function (event) {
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
                    // $('#baudrate').val(result['baudrate'])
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

    // disabling page reload onform submit and updates modbus master tcp configuration
    $('#modbusMasterTCPConfigForm').on('submit', function (event) {
        event.preventDefault()

        var formValues = $('#modbusMasterTCPConfigForm').serializeArray()
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCall',
            value: 'editTCP',
        })

        console.log(formValues)

        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            dataType: 'json',
            type: 'post',
            data: formValues,
            success: function (result) {
                if (result !== 'fail') {
                    // $('#baudrate').val(result['baudrate'])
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
