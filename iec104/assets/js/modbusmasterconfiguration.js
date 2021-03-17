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
                    alert('Port ' + formValues['port'] + ' Updated ')
                } else {
                    alert('Could not update Port ' + formValues['port'])
                }
            },
        })
    })

    var isPortSwitchToggled = false //flag to see if port is changed

    //enabling specific port
    $('form #enableSwitch').on('change', function (event) {
        //avoiding 2nd time change when user does not want to disable as
        //"$(this).bootstrapToggle('on') " will trigger this event listener again.
        if (isPortSwitchToggled) {
            isPortSwitchToggled = false
            return
        }
        var elems = event.target.form.elements //since form is parent element of selected switch

        var formValues = formSerialize(elems)

        formValues['ajaxCall'] = 'enable'

        // if port is disable previously which was enable
        if (!formValues['enableSwitch']) {
            //ask user to disable or not
            if (
                !confirm(
                    'Disabling Port ' +
                        formValues['port'] +
                        ' will delete all modbus device binded to it. Do you want to disable port ?'
                )
            ) {
                // User does not want to disable then enabling again and returning without sending ajax call
                isPortSwitchToggled = true
                $(this).bootstrapToggle('on')
                return
            }
        }

        //ajax call to disable/enable specific port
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

//retrieves form values from form input html elements and converts to key value pair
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
