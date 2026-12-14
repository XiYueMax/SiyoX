package XiYue.SiyoX.Lite.ui;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Path;
import android.util.AttributeSet;
import android.util.TypedValue;
import android.view.View;
import androidx.core.graphics.PathParser;

import java.util.HashMap;
import java.util.Map;

public class VectorIconView extends View {

    public static final int TYPE_CAT_NOTICE = 0;
    public static final int TYPE_CAT_RESOURCE = 1;
    public static final int TYPE_CAT_PY = 2;
    public static final int TYPE_CAT_PYTHON = 2;
    public static final int TYPE_CAT_FEATURE = 3;
    public static final int TYPE_CAT_RES_FEATURE = 3;
    public static final int TYPE_CAT_AUX = 4;
    public static final int TYPE_CAT_AUXILIARY = 4;
    public static final int TYPE_CAT_PROFILE = 5;
    public static final int TYPE_CAT_DEV = 6;
    public static final int TYPE_CAT_ABOUT = 7;

    private static final Map<Integer, String> PATH_DATA_MAP = new HashMap<>();
    private static final Map<Integer, Path> PATH_CACHE = new HashMap<>();

    static {
        PATH_DATA_MAP.put(TYPE_CAT_NOTICE,
                "M12 22c1.1 0 2-.9 2-2h-4c0 1.1.9 2 2 2zm6-6v-5c0-3.07-1.63-5.64-4.5-6.32V4c0-.83-.67-1.5-1.5-1.5s-1.5.67-1.5 1.5v.68C7.64 5.36 6 7.92 6 11v5l-2 2v1h16v-1l-2-2zm-2 1H8v-6c0-2.48 1.51-4.5 4-4.5s4 2.02 4 4.5v6z");

        PATH_DATA_MAP.put(TYPE_CAT_RESOURCE,
                "M10 4H4c-1.1 0-1.99.9-1.99 2L2 18c0 1.1.9 2 2 2h16c1.1 0 2-.9 2-2V8c0-1.1-.9-2-2-2h-8l-2-2z");

        PATH_DATA_MAP.put(TYPE_CAT_PY,
                "M9.4 16.6L4.8 12l4.6-4.6L8 6l-6 6 6 6 1.4-1.4zm5.2 0l4.6-4.6-4.6-4.6L16 6l6 6-6 6-1.4-1.4z");

        PATH_DATA_MAP.put(TYPE_CAT_FEATURE,
                "M20.5 11H19V7c0-1.1-.9-2-2-2h-4V3.5a2.5 2.5 0 0 0-5 0V5H4c-1.1 0-1.99.9-1.99 2v3.8H3.5c1.49 0 2.7 1.21 2.7 2.7s-1.21 2.7-2.7 2.7H2V20c0 1.1.9 2 2 2h3.8v-1.5c0-1.49 1.21-2.7 2.7-2.7s2.7 1.21 2.7 2.7V22H17c1.1 0 2-.9 2-2v-4h1.5a2.5 2.5 0 0 0 0-5z");

        PATH_DATA_MAP.put(TYPE_CAT_AUX,
                "M13 13v8h8v-8h-8zM3 21h8v-8H3v8zM3 3v8h8V3H3zm13.66-1.31L11 7.34 16.66 13l5.66-5.66-5.66-5.65z");

        PATH_DATA_MAP.put(TYPE_CAT_PROFILE,
                "M12 2C6.48 2 2 6.48 2 12s4.48 10 10 10 10-4.48 10-10S17.52 2 12 2zm0 3c1.66 0 3 1.34 3 3s-1.34 3-3 3-3-1.34-3-3 1.34-3 3-3zm0 14.2c-2.5 0-4.71-1.28-6-3.22.03-1.99 4-3.08 6-3.08 1.99 0 5.97 1.09 6 3.08-1.29 1.94-3.5 3.22-6 3.22z");

        PATH_DATA_MAP.put(TYPE_CAT_DEV,
                "M20 8h-2.81c-.45-.78-1.07-1.45-1.82-1.96L17 4.41 15.59 3l-2.17 2.17C12.96 5.06 12.49 5 12 5c-.49 0-.96.06-1.41.17L8.41 3 7 4.41l1.62 1.63C7.88 6.55 7.26 7.22 6.81 8H4v2h2.09c-.05.33-.09.66-.09 1v1H4v2h2v1c0 .34.04.67.09 1H4v2h2.81c1.04 1.79 2.97 3 5.19 3s4.15-1.21 5.19-3H20v-2h-2.09c.05-.33.09-.66.09-1v-1h2v-2h-2v-1c0-.34-.04-.67-.09-1H20V8zm-6 8h-4v-2h4v2zm0-4h-4v-2h4v2z");

        PATH_DATA_MAP.put(TYPE_CAT_ABOUT,
                "M11 7h2v2h-2zm0 4h2v6h-2zm1-9C6.48 2 2 6.48 2 12s4.48 10 10 10 10-4.48 10-10S17.52 2 12 2zm0 18c-4.41 0-8-3.59-8-8s3.59-8 8-8 8 3.59 8 8-3.59 8-8 8z");
    }

    private static synchronized Path getPath(int type) {
        if (PATH_CACHE.containsKey(type)) {
            return PATH_CACHE.get(type);
        }
        String d = PATH_DATA_MAP.get(type);
        if (d == null) return null;
        try {
            Path p = PathParser.createPathFromPathData(d);
            PATH_CACHE.put(type, p);
            return p;
        } catch (Throwable ignored) {
            return null;
        }
    }

    private final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private int iconType = TYPE_CAT_RESOURCE;
    private int iconColor = Color.WHITE;

    public VectorIconView(Context context) {
        this(context, null);
    }

    public VectorIconView(Context context, AttributeSet attrs) {
        super(context, attrs);
        paint.setStyle(Paint.Style.FILL);
    }

    public void setIconType(int type) {
        this.iconType = type;
        invalidate();
    }

    public void setIconColor(int color) {
        this.iconColor = color;
        invalidate();
    }

    public void setColor(int color) {
        setIconColor(color);
    }

    private int dp(float dpValue) {
        return (int) TypedValue.applyDimension(
                TypedValue.COMPLEX_UNIT_DIP,
                dpValue,
                getResources().getDisplayMetrics()
        );
    }

    @Override
    protected void onMeasure(int widthMeasureSpec, int heightMeasureSpec) {
        int defaultSize = dp(20);
        int w = resolveSize(defaultSize, widthMeasureSpec);
        int h = resolveSize(defaultSize, heightMeasureSpec);
        setMeasuredDimension(w, h);
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        float w = getWidth();
        float h = getHeight();
        if (w <= 0 || h <= 0) return;

        Path p = getPath(iconType);
        if (p == null) return;

        paint.setColor(iconColor);
        paint.setStyle(Paint.Style.FILL);

        float scale = Math.min(w, h) / 24.0f;
        float dx = (w - 24.0f * scale) / 2.0f;
        float dy = (h - 24.0f * scale) / 2.0f;

        canvas.save();
        canvas.translate(dx, dy);
        canvas.scale(scale, scale);
        canvas.drawPath(p, paint);
        canvas.restore();
    }
}
