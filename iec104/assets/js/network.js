//$("input[name='sex']:checked").val()
//$("input[name=sex][value=f]").prop('checked', true);
function formSerialize(formElements) {
    formVal = {}
    Object.keys(formElements).map(id => {
        formVal[formElements[id].name] =
            formElements[id].type === 'radio'
                ? $(
                      'form input[type=radio][name=' +
                          formElements[id].name +
                          ']:checked'
                  ).val()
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
    // console.log('inside changeinputprops state ::' + state)
    if (state == 'dhcp') {
        Object.keys(formElements).map(id => {
            // console.log('disabling ' + formElements[id].name)
            if (formElements[id].type !== 'submit') {
                formElements[id].disabled =
                    formElements[id].type === 'radio' ? false : true
            }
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
            // console.log('disabling ' + formElements[id].name)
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
$('form input[type=radio][name=status]').change(function (event) {
    var elems = event.target.form.elements

    //console.log(formSerialize(elems))
    if (this.value == 'dhcp') {
        state = elems.namedItem('status').value
        // stateAttribute()
        changeInputProps(elems)
    } else {
        state = elems.namedItem('status').value
        // stateAttribute()
        changeInputProps(elems)
    }
})
/*------!.Change state--------*/

$(function () {
    state = $("form input[name='status']:checked").val()
    stateAttribute()
    //$('#ethernet1Form #ip1').val('192.45.25.36')
    // //get network summary
    $.ajax({
        dataType: 'json',
        type: 'post',
        data: { ajaxCall: 'getNetworkSummary' },
        success: function (result) {
            if (result !== 'fail') {
                let ethernet0 = result['ethernet0']
                let ethernet1 = result['ethernet1']
                let dns = result['dns']

                //Setting value for ethernet 0
                ethernet0['status'].trim().toLowerCase() === 'dhcp'
                    ? $('#ethernet0Form #dhcp').prop('checked', true)
                    : $('#ethernet0Form #static').prop('checked', true)
                $('#ethernet0Form #ipaddress').val(ethernet0['address'].trim())
                $('#ethernet0Form #ipsubnetmask').val(
                    ethernet0['netmask'].trim()
                )
                $('#ethernet0Form #defaultgateway').val(
                    ethernet0['gateway'].trim()
                )
                $('#ethernet0Form #ethernetName').val(ethernet0['name'].trim())

                $('#ethernet0Form #prednsaddress').val(dns[0].trim())
                $('#ethernet0Form #altdnsaddress').val(dns[1].trim())

                //Setting value for ethernet 1
                ethernet1['status'].trim().toLowerCase() === 'dhcp'
                    ? $('#ethernet1Form #dhcp').prop('checked', true)
                    : $('#ethernet1Form #static').prop('checked', true)

                $('#ethernet1Form #ipaddress').val(ethernet1['address'].trim())
                $('#ethernet1Form #ipsubnetmask').val(
                    ethernet1['netmask'].trim()
                )
                $('#ethernet1Form #defaultgateway').val(
                    ethernet1['gateway'].trim()
                )
                $('#ethernet1Form #ethernetName').val(ethernet1['name'].trim())
                $('#ethernet1Form #prednsaddress').val(dns[2].trim())
                $('#ethernet1Form #altdnsaddress').val(dns[3].trim())

                changeInputProps($('#ethernet0Form')[0].elements)
                changeInputProps($('#ethernet1Form')[0].elements)

                // $('#ethernet1Form #ip1').val(ipv4Details['Netmask'].trim())
                // $('#defaultgateway').val(ipv4Details['Gateway'].trim())
                // // result['parity'] === '0' ? $('#parity').val('none') : null

                // $('#prednsaddress').val(dnsDetails[0].trim())
                // $('#altdnsaddress').val(dnsDetails[1].trim())
            } else {
                alert('Could not get configuration details')
            }
        },
    })

    // disabling page reload onform submit and updates network configuration

    $('form').on('submit', function (event) {
        event.preventDefault()

        formValues = formSerialize(event.target.elements) //returns key(input name) value (input value) pair

        //if dhcp then take all form values else return only config
        dataToSend =
            formValues['dhcp'] !== 'dhcp'
                ? formValues
                : { name: 'ip', value: $("input[name='ip']:checked").val() }

        dataToSend['ajaxCall'] = 'edit'

        //ajax call to update configuration and  get uddated configuration in json (since url is not defined it is handled on the same php)
        $.ajax({
            // dataType: 'json',
            type: 'post',
            data: dataToSend,
            success: function (result) {
                console.log(result)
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

                    alert('Updated')
                } else {
                    alert('Could not update configuration')
                }
            },
        })
    })
})
