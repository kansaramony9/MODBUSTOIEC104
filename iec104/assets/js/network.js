//$("input[name='sex']:checked").val()
//$("input[name=sex][value=f]").prop('checked', true);
function formSerialize(formElements) {
    formVal = {}
    Object.keys(formElements).map(id => {
        formVal[formElements[id].name] =
            formElements[id].type === 'radio    '
                ? formElements[id].checked
                : formElements[id].value
    })
    return formVal
}

function stateAttribute() {
    if (state == 'dhcp') {
        $('#ipaddress').attr({ disabled: true })
        $('#ipsubnetmask').attr('disabled', true)
        $('#defaultgateway').attr('disabled', true)
        $('#prednsaddress').attr('disabled', true)
        $('#altdnsaddress').attr('disabled', true)
        document.getElementById('ipaddress').style.cursor = 'not-allowed'
        document.getElementById('ipsubnetmask').style.cursor = 'not-allowed'
        document.getElementById('defaultgateway').style.cursor = 'not-allowed'
        document.getElementById('prednsaddress').style.cursor = 'not-allowed'
        document.getElementById('altdnsaddress').style.cursor = 'not-allowed'
    } else {
        $('#ipaddress').removeAttr('disabled', false)
        $('#ipsubnetmask').removeAttr('disabled', false)
        $('#defaultgateway').removeAttr('disabled', false)
        $('#prednsaddress').removeAttr('disabled', false)
        $('#altdnsaddress').removeAttr('disabled', false)
        document.getElementById('ipaddress').style.cursor = 'auto'
        document.getElementById('ipsubnetmask').style.cursor = 'pointer'
        document.getElementById('defaultgateway').style.cursor = 'auto'
        document.getElementById('prednsaddress').style.cursor = 'auto'
        document.getElementById('altdnsaddress').style.cursor = 'auto'
    }
}

function changeInputProps(formElements) {
    console.log('inside changeinputprops state ::' + state)
    if (state == 'dhcp') {
        Object.keys(formElements).map(id => {
            console.log('disabling ' + formElements[id].name)
            formElements[id].disabled =
                formElements[id].type === 'radio' ? false : true
        })
        // $('#ipaddress').attr({ disabled: true })
        // $('#ipsubnetmask').attr('disabled', true)
        // $('#defaultgateway').attr('disabled', true)
        // $('#prednsaddress').attr('disabled', true)
        // $('#altdnsaddress').attr('disabled', true)
        // document.getElementById('ipaddress').style.cursor = 'not-allowed'
        // document.getElementById('ipsubnetmask').style.cursor = 'not-allowed'
        // document.getElementById('defaultgateway').style.cursor = 'not-allowed'
        // document.getElementById('prednsaddress').style.cursor = 'not-allowed'
        // document.getElementById('altdnsaddress').style.cursor = 'not-allowed'
    } else {
        Object.keys(formElements).map(id => {
            console.log('disabling ' + formElements[id].name)
            formElements[id].disabled = false
        })
        // $('#ipaddress').removeAttr('disabled', false)
        // $('#ipsubnetmask').removeAttr('disabled', false)
        // $('#defaultgateway').removeAttr('disabled', false)
        // $('#prednsaddress').removeAttr('disabled', false)
        // $('#altdnsaddress').removeAttr('disabled', false)
        // document.getElementById('ipaddress').style.cursor = 'auto'
        // document.getElementById('ipsubnetmask').style.cursor = 'pointer'
        // document.getElementById('defaultgateway').style.cursor = 'auto'
        // document.getElementById('prednsaddress').style.cursor = 'auto'
        // document.getElementById('altdnsaddress').style.cursor = 'auto'
    }
}

/*------Change state--------*/
$('form input[type=radio][name=ip]').change(function (event) {
    var elems = event.target.form.elements

    console.log(formSerialize(elems))
    if (this.value == 'dhcp') {
        state = elems.namedItem('ip').value
        // stateAttribute()
        changeInputProps(elems)
    }
    if (this.value == 'manual') {
        state = elems.namedItem('ip').value
        // stateAttribute()
        changeInputProps(elems)
    }
})
/*------!.Change state--------*/

$(function () {
    state = $("form input[name='ip']:checked").val()
    stateAttribute()

    // $('#destination')
    // //get network summary
    // $.ajax({
    //     dataType: 'json',
    //     type: 'post',
    //     data: { ajaxCall: 'getNetworkSummary' },
    //     success: function (result) {
    //         console.log(result)
    //         if (result !== 'fail') {
    //             let ipv4Details = result['ipv4']
    //             let dnsDetails = result['dns']

    //             ipv4Details['Method'].trim().toLowerCase() === 'dhcp'
    //                 ? $('input[name=ip][value=dhcp]').prop('checked', true)
    //                 : $('input[name=ip][value=manual]').prop('checked', true)

    //             $('#ipaddress').val(ipv4Details['Address'].trim())
    //             $('#ipsubnetmask').val(ipv4Details['Netmask'].trim())
    //             $('#defaultgateway').val(ipv4Details['Gateway'].trim())
    //             // result['parity'] === '0' ? $('#parity').val('none') : null

    //             $('#prednsaddress').val(dnsDetails[0].trim())
    //             $('#altdnsaddress').val(dnsDetails[1].trim())
    //         } else {
    //             alert('Could not get configuration details')
    //         }
    //     },
    // })

    // disabling page reload onform submit and updates network configuration

    $('#networkForm').on('submit', function (event) {
        alert('Form submitted')
        event.preventDefault()

        formValues = formSerialize(event.target.elements) //returns key(input name) value (input value) pair

        console.log(formValues)
        //if dhcp then take all form values else return only config
        dataToSend =
            formValues['dhcp'] !== 'dhcp'
                ? formValues
                : [
                      {
                          name: 'ip',
                          value: $("input[name='ip']:checked").val(),
                      },
                  ]

        dataToSend.push({
            name: 'ajaxCall',
            value: 'edit',
        })

        console.log(dataToSend)
        return
        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            dataType: 'json',
            type: 'post',
            data: dataToSend,
            success: function (result) {
                // console.log(result)
                if (result === 'success') {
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
