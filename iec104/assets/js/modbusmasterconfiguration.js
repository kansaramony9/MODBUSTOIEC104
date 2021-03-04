$(function () {
    //get modbus master configuration details
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: { ajaxCall: 'getModbusMasterConfiguration' },
        success: function (result) {
            if (result !== 'fail') {
                $('#baudrate').val(result['baudrate'])
                $('#databits').val(result['databits'])
                $('#stopbits').val(result['stopbits'])
                result['parity'] === '0' ? $('#parity').val('none') : null
            } else {
                alert('Could not get configuration details')
            }
        },
    })
    // disabling page reload onform submit and updates modbus master configuration
    $('#modbusMasterConfigForm').on('submit', function (event) {
        event.preventDefault()
        var formValues = $('#modbusMasterConfigForm').serializeArray()
        //to differentiate ajax call for php
        formValues.push({
            name: 'ajaxCall',
            value: 'edit',
        })

        console.log(formValues)

        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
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
