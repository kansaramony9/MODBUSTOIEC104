$(function () {
    //get modbus master configuration details
    // $.ajax({
    //     dataType: 'json',
    //     type: 'post',
    //     data: { ajaxCall: 'getModbusMasterConfiguration' },
    //     success: function (result) {
    //         if (result !== 'fail') {
    //             $('#baudrate').val(result['baudrate'])
    //             $('#databits').val(result['databits'])
    //             $('#stopbits').val(result['stopbits'])
    //             result['parity'] === '0' ? $('#parity').val('none') : null
    //         } else {
    //             alert('Could not get configuration details')
    //         }
    //     },
    // })

    // disabling page reload onform submit and updates modbus master configuration
    // $(
    //     '#modbusMasterConfigForm1, #modbusMasterConfigForm2, #modbusMasterConfigForm3, #modbusMasterConfigForm4'
    // )
    $('form').on('submit', function (event) {
        event.preventDefault()

        var formValues = formSerialize(event.target.elements)
        //to differentiate ajax call for php
        formValues['ajaxCall'] = 'edit'

        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            dataType: 'json',
            type: 'post',
            data: formValues,
            success: function (result) {
                if (result !== 'fail') {
                    // $('#databits').val(result['databit'])
                    // $('#stopbit').val(result['stopbit'])
                    // $('#parity').val(result['ip4'])

                    // description = $('#description').val()
                    // baudrate = $('#baudrate').val()
                    // databit = $('#databit').val()
                    // stopbit = $('#stopbit').val()
                    // parity = $('#parity').val()
                    // aldc = $('#aldc').val()

                    alert('Port ' + formValues['port'] + ' Updated ')
                } else {
                    alert('Could not update Port ' + formValues['port'])
                }
            },
        })
    })

    var isPortSwitchToggled = false

    //enabling specific port
    $('form #enableSwitch').on('change', function (event) {
        //avoiding 2nd time change if user does not want to disable
        if (isPortSwitchToggled) {
            isPortSwitchToggled = false
            return
        }
        var elems = event.target.form.elements //since form is parent element of selected switch

        var formValues = formSerialize(elems)

        formValues['ajaxCall'] = 'enable'

        if (!formValues['enableSwitch']) {
            if (!confirm('Do you want to disable port ?')) {
                // User does not want to disable
                isPortSwitchToggled = true
                $(this).bootstrapToggle('on')
                return
            }
        }

        $.ajax({
            type: 'post',
            data: formValues,
            success: function (result) {
                if (result !== 'fail') {
                    str = formValues['enableSwitch'] ? ' Enabled' : ' Disabled'
                    alert('Port ' + formValues['port'] + ' ' + str)
                } else {
                    alert('Could not enable Port ' + formValues['port'])
                }
            },
        })
    })
})
function formSerialize(formElements) {
    formVal = {}
    Object.keys(formElements).map(id => {
        formVal[formElements[id].name] =
            formElements[id].type === 'checkbox'
                ? formElements[id].checked
                : formElements[id].value
    })
    return formVal
}
