document.addEventListener('DOMContentLoaded', function () {
    let t = '',
        c = document.getElementById('c'),
        ctx = c.getContext('2d')
    function r(m, M) {
        return Math.floor(Math.random() * (M - m + 1)) + m
    }
    function g(l = 5) {
        t = ''
        ctx.clearRect(0, 0, 160, 50)
        ctx.fillStyle = '#f9f9f9'
        ctx.fillRect(0, 0, 160, 50)
        for (let i = 0; i < 15; i++) {
            ctx.fillStyle = `rgba(${r(220, 255)},${r(220, 255)},${r(
                220,
                255
            )},${(Math.random() * 0.15 + 0.1).toFixed(2)})`
            ctx.beginPath()
            ctx.arc(r(0, 160), r(0, 50), r(10, 30), 0, Math.PI * 2)
            ctx.fill()
        }
        for (let i = 0; i < 20; i++) {
            ctx.fillStyle = `rgba(${r(180, 240)},${r(180, 240)},${r(
                180,
                240
            )},${(Math.random() * 0.3 + 0.1).toFixed(2)})`
            ctx.beginPath()
            ctx.arc(r(0, 160), r(0, 50), r(8, 18), 0, Math.PI * 2)
            ctx.fill()
        }
        for (let i = 0; i < 25; i++) {
            ctx.strokeStyle = `rgba(${r(150, 230)},${r(150, 230)},${r(
                150,
                230
            )},0.2)`
            ctx.beginPath()
            ctx.moveTo(r(0, 160), r(0, 50))
            ctx.lineTo(r(0, 160), r(0, 50))
            ctx.stroke()
        }
        for (let i = 0; i < 160; i++) {
            ctx.fillStyle = `rgba(${r(100, 200)},${r(100, 200)},${r(
                100,
                200
            )},${(Math.random() * 0.2).toFixed(2)})`
            ctx.beginPath()
            ctx.arc(r(0, 160), r(0, 50), 1, 0, Math.PI * 2)
            ctx.fill()
        }
        let chars = 'ABCDEFGHJKMNPQRSTUVWXYZ23456789',
            x = 20
        ctx.textAlign = 'center'
        ctx.textBaseline = 'middle'
        // Retrieve the CAPTCHA string from hidden element
        let captchaText = ''
        const hiddenInput = document.getElementById('captcha-value')

        if (hiddenInput) {
            captchaText = hiddenInput.value || hiddenInput.dataset.captcha || ''
            captchaText = captchaText.replace(/<!--#c-->/g, '').trim()
        }

        for (let i = 0; i < l; i++) {
            //let cChar = chars[r(0, chars.length - 1)];
            //t += cChar;
            let cChar = captchaText[i]

            let yOffset = r(-10, 10),
                angle = (Math.random() - 0.5) * 0.5,
                clipY = r(-8, 8)
            let isBlurred = Math.random() < 0.5
            let fontSize = isBlurred ? 28 : 26
            ctx.font = `${fontSize}px Arial`
            ctx.save()
            ctx.translate(x, 25 + yOffset)
            ctx.rotate(angle)
            ctx.beginPath()
            ctx.rect(-13, -18 + clipY, 26, 36 - Math.abs(clipY))
            ctx.clip()
            if (isBlurred) {
                ctx.shadowColor = 'rgba(0,0,0,0.5)'
                ctx.shadowBlur = r(3, 6)
            }
            ctx.fillStyle = `rgba(${r(0, 100)},${r(0, 100)},${r(0, 100)},1)`
            ctx.fillText(cChar, 0, 0)
            ctx.restore()
            x += 28
        }

        t = captchaText
    }
    window.v = function () {
        let input = document.getElementById('i').value.trim().toUpperCase()
        if (input !== t) {
            alert('✖ CAPTCHA incorrect')
            g()
            return false
        }
        return true
    }
    g()
})
