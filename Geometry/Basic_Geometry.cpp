typedef long double ld;
const ld EPS = 1e-9;
typedef ld T;
typedef complex<T> pt;
#define x real()
#define y imag()
// مربع طول المتجه (|p|^2 = x^2 + y^2) - مفيد لتجنب sqrt والحفاظ على الدقة
T sq(pt p)
{
    return p.x * p.x + p.y * p.y;
}

// الضرب القياسي (Dot Product): v.x*w.x + v.y*w.y = |v||w|cos(theta)
// موجب: زاوية حادة | صفر: متعامدان | سالب: زاوية منفرجة
T dot(pt v, pt w)
{
    return v.x * w.x + v.y * w.y;
}

// الضرب الاتجاهي في 2D (Cross Product): v.x*w.y - v.y*w.x = |v||w|sin(theta)
// موجب: w يسار v (عكس عقارب الساعة) | سالب: w يمين v (مع عقارب الساعة) | صفر: على استقامة واحدة
T cross(pt v, pt w)
{
    return v.x * w.y - v.y * w.x;
}

// دالة تحديد الإشارة (-1 أو 0 أو 1) مع مراعاة هامش الخطأ EPS للـ floating-point
int sgn(T val)
{
    if (val > EPS) return 1;
    if (val < -EPS) return -1;
    return 0;
}

// التحقق هل المتجهان v و w متعامدان أم لا
bool isPerp(pt v, pt w)
{
    return fabs(dot(v, w)) < EPS;
}

// إرجاع المتجه العمودي على p (تدوير 90 درجة عكس عقارب الساعة)
pt prep(pt p)
{
    return {-p.y, p.x};
}

//////////////// TRANSFORMATIONS (التحويلات الهندسية) ////////////////////////

// إزاحة النقطة p بمقدار المتجه v
pt translate(pt v, pt p) { return p + v; }

// تكبير أو تصغير موضع النقطة p بالنسبة لمركز التحجيم c بمعامل factor
// pt scale(pt c, ld factor, pt p)
// {
//     return c + (p - c) * factor;
// }

// تدوير النقطة p حول المركز c بزاوية a (بالتقدير الدائري Radian) عكس عقارب الساعة
// pt rot(pt p, pt c, ld a)
// {
//     pt v = p - c;
//     pt rotate = {cos(a), sin(a)}; // e^(i*a) = cos(a) + i*sin(a)
//     return c + rotate * v;
// }

// تحويل خطي (تشابه/تدوير/إزاحة) ينقل النقطتين p, q إلى fp, fq، ويحسب صورة النقطة r
pt linearTransfo(pt p, pt q, pt r, pt fp, pt fq)
{
    return fp + (r - p) * (fq - fp) / (q - p);
}

/////////////// Angles (الزوايا والاتجاهات) //////////////////////////

// اختبار الاتجاه (Orientation): موقع النقطة c بالنسبة للشعاع المتجه من a إلى b
// موجب: c على اليسار (CCW) | سالب: c على اليمين (CW) | صفر: على استقامة واحدة
T orient(pt a, pt b, pt c)
{
    return cross(b - a, c - a);
}

// حساب الزاوية الصغرى غير الموجهة بين متجهين في المدى [0, PI]
// clamp تمنع أخطاء الدقة التي قد تجعل القيمة خارج [-1, 1] فتنتج NaN في acos
T angle(pt v, pt w)
{
    return acos(clamp(dot(v, w) / abs(v) / abs(w), (T)-1.0, (T)1.0));
}

// حساب الزاوية الموجهة BAC مقاسة عكس عقارب الساعة في المدى [0, 2*PI)
T orientedAngle(pt a, pt b, pt c)
{
    ld ampli = angle(b - a, c - a);
    if (orient(a, b, c) > 0) return ampli;
    else return 2 * PI - ampli;
}

// حساب زاوية الدوران من الشعاع AB إلى AC بإشارة في المدى [-PI, PI]
// موجبة إذا كان الدوران عكس عقارب الساعة، وسالبة إذا كان مع عقارب الساعة
T angleTravelled(pt a, pt b, pt c)
{
    ld ampli = angle(b - a, c - a);
    if (orient(a, b, c) > 0) return ampli;
    else return -ampli;
}

// التحقق هل النقطة p تقع داخل الزاوية BAC (أو على ضلعيها) أم لا
bool inAngle(pt a, pt b, pt c, pt p)
{
    T abp = orient(a, b, p), acp = orient(a, c, p), abc = orient(a, b, c);
    if (abc < 0) swap(abp, acp); // توحيد الترتيب ليكون عكس عقارب الساعة
    return (abp >= 0 && acp <= 0) ^ (abc < 0);
}

////////////////////////////////////////// LINES (الخطوط المستقيمة) //////////////////////////////////////////

struct line
{
    pt v; // متجه اتجاه الخط المستقيم
    T c; // الثابت في المعادلة المتجهة: cross(v, P) = c

    // بناء خط من متجه اتجاه وثابت
    line(pt v, T c) : v(v), c(c)
    {
    }

    // بناء خط من المعادلة الكارتيزية ax + by = c
    line(T a, T b, T _c)
    {
        v = {b, -a};
        c = _c;
    }

    // بناء خط مستقيم يمر بالنقطتين p و q
    line(pt p, pt q)
    {
        v = q - p;
        c = cross(v, p);
    }

    // يحدد جهة النقطة p بالنسبة للخط (موجب يسار الخط، سالب يمينه، صفر على الخط)
    T side(pt p) { return cross(v, p) - c; }

    // أقصر مسافة عمودية من النقطة p إلى الخط المستقيم
    ld dist(pt p) { return abs(side(p)) / abs(v); }

    // مربع أقصر مسافة من النقطة p إلى الخط المستقيم
    double sqDist(pt p) { return side(p) * side(p) / (T)sq(v); }

    // إنشاء خط مستقيم عمودي على الخط الحالي ويمر بالنقطة p
    line prepThrought(pt p) { return {p, p + prep(v)}; }

    // مقارنة ترتيب مسقطي النقطتين p و q على الخط (هل p تسبق q في اتجاه المتجه v)
    bool cmpProj(pt p, pt q)
    {
        return dot(v, p) < dot(v, q);
    }

    // إزاحة الخط المستقيم بمقدار المتجه t
    line translate(pt t) { return {v, c + cross(v, t)}; }

    // إزاحة الخط موازياً لنفسه جهة اليسار بمسافة dist
    line shiftLeft(T dist) { return {v, c + dist * abs(v)}; }
    line shiftRight(T dist) { return {v, c - dist * abs(v)}; }

    // إيجاد إحداثيات المسقط العمودي (Projection) للنقطة p على الخط
    pt proj(pt p) { return p - prep(v) * side(p) / sq(v); }

    // إيجاد صورة النقطة p بالانعكاس (Reflection) حول الخط
    pt refl(pt p) { return p - prep(v) * (T)2.0 * side(p) / sq(v); }
};

// إيجاد نقطة تقاطع خطين مستقيمين l1 و l2 وتخزينها في out
// ترجع false إذا كان الخطان متوازيين أو منطبقين
bool inter(line l1, line l2, pt& out)
{
    T d = cross(l1.v, l2.v);
    if (fabs(d) < EPS) return false;
    out = (l2.v * l1.c - l1.v * l2.c) / d; // يتطلب أن يكون النوع T عشرياً (floating-point)
    return true;
}

// إيجاد منصف الزاوية بين خطين غير متوازيين
// interior = true للمنصف الداخلي للزاوية الحادة/المتجهة، و false للمنصف الخارجي
// line bisector(line l1, line l2, bool interior)
// {
//     assert(cross(l1.v, l2.v) != 0); // يشترط ألا يكون الخطان متوازيين
//     ld sign = interior ? 1 : -1;
//     return {
//         l2.v / abs(l2.v) + l1.v / abs(l1.v) * sign,
//         l2.c / abs(l2.v) + l1.c / abs(l1.v) * sign
//     };
// }

////////////////////////////////////////// SEGMENTS (القطع المستقيمة) //////////////////////////////////////////

// التحقق هل النقطة p تقع داخل أو على محيط الدائرة التي قطرها AB (الزاوية APB >= 90)
bool inDisk(pt a, pt b, pt p)
{
    return dot(a - p, b - p) <= EPS;
}

// التحقق هل النقطة c تقع على القطعة المستقيمة AB (على استقامة واحدة + بين الطرفين)
bool onSegment(pt a, pt b, pt c)
{
    return orient(a, b, c) == 0 && inDisk(a, b, c);
}

// التقاطع الفعلي (Proper Intersection) لقطعتين AB و CD في نقطة داخلية واحدة
// لا يشمل تلامس الأطراف أو التطابق الجزئي
bool properInter(pt a, pt b, pt c, pt d, pt& out)
{
    T oa = orient(c, d, a),
      ob = orient(c, d, b),
      oc = orient(a, b, c),
      od = orient(a, b, d);
    // التقاطع الفعلي يحدث فقط إذا كان طرفا كل قطعة على جهتين مختلفتين من القطعة الأخرى
    if (sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0)
    {
        out = (a * ob - b * oa) / (ob - oa);
        return true;
    }
    return false;
}

// إيجاد جميع نقاط التقاطع بين القطعتين المستقيمتين AB و CD (سواء تقاطع فعلي أو تلامس أطراف أو تطابق)
set<pair<ld, ld>> inters(pt a, pt b, pt c, pt d)
{
    set<pair<ld, ld>> s;
    pt out;
    if (a == c || a == d)
    {
        s.insert(make_pair(a.x, a.y));
    }
    if (b == c || b == d)
    {
        s.insert(make_pair(b.x, b.y));
    }
    if (s.size()) return s;

    if (properInter(a, b, c, d, out)) return {make_pair(out.x, out.y)};
    if (onSegment(c, d, a)) s.insert(make_pair(a.x, a.y));
    if (onSegment(c, d, b)) s.insert(make_pair(b.x, b.y));
    if (onSegment(a, b, c)) s.insert(make_pair(c.x, c.y));
    if (onSegment(a, b, d)) s.insert(make_pair(d.x, d.y));

    return s;
}

// حساب أقصر مسافة بين النقطة p والقطعة المستقيمة AB
ld segPoint(pt a, pt b, pt p)
{
    if (a != b)
    {
        line l(a, b);
        // إذا كان المسقط العمودي للنقطة p يقع بين A و B، فالمسافة هي البعد العمودي عن الخط
        if (l.cmpProj(a, p) && l.cmpProj(p, b))
            return l.dist(p);
    }
    // خلاف ذلك، أقرب نقطة هي أحد طرفي القطعة A أو B
    return min(abs(p - a), abs(p - b));
}


// حساب أقصر مسافة بين القطعتين المستقيمتين AB و CD
ld segSeg(pt a, pt b, pt c, pt d)
{
    pt dummy;
    if (properInter(a, b, c, d, dummy))
        return 0; // إذا تقاطعتا فالمسافة صفر
    return min({
        segPoint(a, b, c), segPoint(a, b, d),
        segPoint(c, d, a), segPoint(c, d, b)
    });
}


////////////////////////////////////////// RAYS (الأشعة) //////////////////////////////////////////
// ملاحظة: أي شعاع AB في الدوال التالية يبدأ من نقطة البداية A ويمر بالنقطة B ممتداً إلى ما لا نهاية

// التحقق هل النقطة p تقع على الشعاع AB (على استقامة واحدة مع AB وفي نفس اتجاهه)
bool onRay(pt a, pt b, pt p)
{
    if (a == b) return abs(p - a) <= EPS;
    // التحقق من الاستقامة (البعد العمودي <= EPS) + أن p تقع في الاتجاه الأمامي من A نحو B
    return fabs(orient(a, b, p)) <= EPS * abs(b - a) &&
        dot(b - a, p - a) >= -EPS * abs(b - a);
}

// حساب أقصر مسافة بين النقطة p والشعاع AB (يبدأ من A ويمر بـ B)
ld rayPoint(pt a, pt b, pt p)
{
    if (a != b)
    {
        line l(a, b);
        // إذا كان المسقط العمودي للنقطة p يقع أمام نقطة البداية A في اتجاه الشعاع
        if (l.cmpProj(a, p))
            return l.dist(p);
    }
    // خلاف ذلك، أقرب نقطة هي نقطة بداية الشعاع A
    return abs(p - a);
}

// إيجاد نقطة تقاطع الشعاع AB مع الخط المستقيم l وتخزينها في out
// ترجع false إذا كانا متوازيين أو كان الشعاع يتجه بعيداً عن الخط
bool rayLineInter(pt a, pt b, line l, pt& out)
{
    if (a == b)
    {
        if (fabs(l.side(a)) <= EPS * abs(l.v))
        {
            out = a;
            return true;
        }
        return false;
    }
    line rayL(a, b);
    if (!inter(rayL, l, out)) return false;
    return dot(b - a, out - a) >= -EPS * abs(b - a);
}

// إيجاد نقطة تقاطع الشعاع AB مع القطعة المستقيمة CD وتخزينها في out
// ترجع false في حالة عدم التقاطع أو التوازي
bool raySegInter(pt a, pt b, pt c, pt d, pt& out)
{
    if (a == b)
    {
        if (onSegment(c, d, a))
        {
            out = a;
            return true;
        }
        return false;
    }
    if (c == d)
    {
        if (onRay(a, b, c))
        {
            out = c;
            return true;
        }
        return false;
    }
    line l1(a, b), l2(c, d);
    if (!inter(l1, l2, out)) return false;
    // التأكد أن نقطة التقاطع في الاتجاه الأمامي للشعاع AB ومحصورة بين طرفي القطعة CD
    return dot(b - a, out - a) >= -EPS * abs(b - a) && inDisk(c, d, out);
}

// إيجاد نقطة تقاطع الشعاع AB مع الشعاع CD وتخزينها في out
// ترجع false في حالة عدم التقاطع أو التوازي
bool rayRayInter(pt a, pt b, pt c, pt d, pt& out)
{
    if (a == b)
    {
        if (onRay(c, d, a))
        {
            out = a;
            return true;
        }
        return false;
    }
    if (c == d)
    {
        if (onRay(a, b, c))
        {
            out = c;
            return true;
        }
        return false;
    }
    line l1(a, b), l2(c, d);
    if (!inter(l1, l2, out)) return false;
    // التأكد أن نقطة التقاطع تقع في الاتجاه الأمامي لكلا الشعاعين
    return dot(b - a, out - a) >= -EPS * abs(b - a) &&
        dot(d - c, out - c) >= -EPS * abs(d - c);
}

// حساب أقصر مسافة بين الشعاع AB والخط المستقيم l
ld rayLine(pt a, pt b, line l)
{
    pt dummy;
    if (rayLineInter(a, b, l, dummy)) return 0; // إذا تقاطعا فالمسافة صفر
    return l.dist(a); // أقرب نقطة هي بداية الشعاع A (سواء موازي للخط أو مبتعد عنه)
}

// حساب أقصر مسافة بين القطعة المستقيمة AB والشعاع CD (يبدأ من C ويمر بـ D)
ld segRay(pt a, pt b, pt c, pt d)
{
    pt dummy;
    if (raySegInter(c, d, a, b, dummy)) return 0; // إذا تقاطعا فالمسافة صفر
    // أقرب مسافة تكون عند أحد أطراف القطعة (A أو B) بالنسبة للشعاع، أو بداية الشعاع (C) بالنسبة للقطعة
    return min({
        rayPoint(c, d, a),
        rayPoint(c, d, b),
        segPoint(a, b, c)
    });
}

// حساب أقصر مسافة بين الشعاع AB (يبدأ من A) والشعاع CD (يبدأ من C)
ld rayRay(pt a, pt b, pt c, pt d)
{
    pt dummy;
    if (rayRayInter(a, b, c, d, dummy)) return 0; // إذا تقاطعا فالمسافة صفر
    // أقرب مسافة تكون من بداية أحد الشعاعين للشعاع الآخر
    return min(rayPoint(a, b, c), rayPoint(c, d, a));
}

////////////////////// POLYGONS (المضلعات) ////////////////////////////

// حساب مساحة المثلث ABC باستخدام نصف قيمة الضرب الاتجاهي
ld areaTriangle(pt a, pt b, pt c)
{
    return abs(cross(b - a, c - a)) / 2.0;
}

// حساب مساحة أي مضلع بسيط (محدب أو مقعر) باستخدام صيغة Shoelace
// يشترط أن تكون نقاط المضلع p مرتبة بالتتابع (مع أو عكس عقارب الساعة)
ld areaPolygon(vector<pt> p)
{
    ld area = 0.0;
    for (int i = 0, n = p.size(); i < n; i++)
    {
        area += cross(p[i], p[(i + 1) % n]); // %n لربط آخر نقطة بأول نقطة
    }
    return abs(area) / 2.0;
}

// دالة مساعدة تتحقق هل إحداثي y للنقطة p أكبر من أو يساوي إحداثي y للنقطة a
bool above(pt a, pt p)
{
    return p.y >= a.y;
}

// تتحقق هل الضلع PQ يقطع الشعاع الأفقي الخارج من النقطة a نحو اليمين (+infinity)
bool crossesRay(pt a, pt p, pt q)
{
    return (above(a, q) - above(a, p)) * orient(a, p, q) > 0;
}

// خوارزمية Ray Casting للتحقق هل النقطة a تقع داخل المضلع p أم خارجه
// strict = true: تعتبر النقاط الواقعة على حدود المضلع خارج المضلع (ترجع false)
// strict = false: تعتبر النقاط الواقعة على حدود المضلع داخل المضلع (ترجع true)
bool inPolygon(vector<pt> p, pt a, bool strict = true)
{
    int numCrossings = 0;
    for (int i = 0, n = p.size(); i < n; i++)
    {
        if (onSegment(p[i], p[(i + 1) % n], a))
            return !strict; // النقطة تقع على أحد أضلاع المضلع
        numCrossings += crossesRay(a, p[i], p[(i + 1) % n]);
    }
    return numCrossings & 1; // إذا كان عدد التقاطعات فردياً فالنقطة داخل المضلع
}
