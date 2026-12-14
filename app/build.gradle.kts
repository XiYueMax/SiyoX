import java.util.Properties

plugins {
    alias(libs.plugins.androidApplication)
}

val localProperties = Properties().apply {
    val propertiesFile = rootProject.file("local.properties")
    if (propertiesFile.isFile) {
        propertiesFile.reader(Charsets.UTF_8).use { load(it) }
    }
}

android {
    namespace = "XiYue.SiyoX.Lite"
    compileSdk = 37

    defaultConfig {
        applicationId = "XiYue.SiyoX.Lite"
        minSdk = 26
        targetSdk = 35
        versionCode = 4
        versionName = "1.0.4"

        testInstrumentationRunner = "androidx.test.runner.AndroidJUnitRunner"

        ndk {
            abiFilters += setOf("arm64-v8a")
        }

        externalNativeBuild {
            cmake {
                arguments += listOf("-DANDROID_STL=c++_static")
            }
        }
    }

    val releaseStoreFile = localProperties.getProperty("siyox.signing.storeFile")
    if (!releaseStoreFile.isNullOrBlank()) {
        signingConfigs.create("release") {
            storeFile = file(releaseStoreFile)
            storePassword = localProperties.getProperty("siyox.signing.storePassword")
            keyAlias = localProperties.getProperty("siyox.signing.keyAlias")
            keyPassword = localProperties.getProperty("siyox.signing.keyPassword")
            enableV1Signing = true
            enableV2Signing = true
        }
    }

    buildTypes {
        release {
            isMinifyEnabled = true
            isShrinkResources = true
            signingConfig = signingConfigs.findByName("release")
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
        }
        debug {
            isMinifyEnabled = true
            isShrinkResources = true
            applicationIdSuffix = ""
            signingConfig = null
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
        }
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }

    buildFeatures {
        buildConfig = true
    }

    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
        }
    }

    packaging {
        jniLibs {
            excludes += "**/libc++_shared.so"
        }
    }

    packaging {
        resources {
            excludes += setOf(
                "/META-INF/{AL2.0,LGPL2.1}",
                "/META-INF/*.version",
                "/META-INF/**/LICENSE*",
                "/META-INF/**/NOTICE*",
                "/META-INF/**/license*",
                "/META-INF/**/notice*",
                "/META-INF/**/*.properties",
                "/META-INF/*.kotlin_module",
                "META-INF/*.kotlin_module",
                "/kotlin/**",
                "kotlin/**",
                "**/*.kotlin_builtins",
                "**/*.kotlin_metadata",
                "DebugProbesKt.bin",
                "/DebugProbesKt.bin",
                "**/*.bin",
                "/assets/dexopt/**",
                "assets/dexopt/**",
                "**/*.prof",
                "**/*.profm"
            )
        }
    }
}

tasks.matching { it.name.contains("ArtProfile") || it.name.contains("BaselineProfile") }.configureEach {
    enabled = false
}

tasks.withType<JavaCompile> {
    options.encoding = "UTF-8"
}

dependencies {
    implementation("androidx.core:core:1.15.0")
    implementation("androidx.appcompat:appcompat:1.7.0")

compileOnly("de.robv.android.xposed:api:82")
}
