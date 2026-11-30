//
// Decompiled by Jadx - 1358ms
//
package jp.co.bandainamcogames.Smap.util;

import android.util.Log;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import org.apache.http.HttpEntity;
import org.apache.http.HttpResponse;
import org.apache.http.client.methods.HttpGet;
import org.apache.http.client.methods.HttpPost;
import org.apache.http.client.methods.HttpUriRequest;
import org.apache.http.entity.ByteArrayEntity;
import org.apache.http.impl.client.DefaultHttpClient;
import org.apache.http.params.HttpConnectionParams;
import org.apache.http.params.HttpParams;
import org.apache.http.util.EntityUtils;

public class HttpControl {
    private static final String CONTENT_TYPE = "application/json";
    private static final String RES_STR_CODE = "UTF-8";
    private static String _user_agent = null;
    public static int _conn_timeout_time = 5000;
    public static int _so_timeout_time = 20000;

    private static HttpEntity connect(HttpUriRequest httpUriRequest) {
        try {
            DefaultHttpClient defaultHttpClient = new DefaultHttpClient();
            HttpParams params = defaultHttpClient.getParams();
            if (_user_agent != null) {
                params.setParameter("http.useragent", _user_agent);
            }
            HttpConnectionParams.setConnectionTimeout(params, _conn_timeout_time);
            HttpConnectionParams.setSoTimeout(params, _so_timeout_time);
            HttpResponse execute = defaultHttpClient.execute(httpUriRequest);
            int statusCode = execute.getStatusLine().getStatusCode();
            if (statusCode == 200) {
                return execute.getEntity();
            }
            Log.e("HttpControl", "connect status error:" + statusCode);
            return null;
        } catch (Exception e) {
            Log.e("HttpControl", "connect error:" + e);
            return null;
        }
    }

    public static byte[] connectGetBinary(String str) {
        FileInputStream fileInputStream;
        FileOutputStream fileOutputStream;
        FileInputStream fileInputStream2;
        FileOutputStream fileOutputStream2;
        FileInputStream fileInputStream3;
        byte[] bArr;
        try {
            HttpEntity connect = connect(new HttpGet(str));
            if (connect != null) {
                try {
                    try {
                        FileOutputStream fileOutputStream3 = new FileOutputStream(new File(com.gdgohan.tapbattle.apk.Utility.GetGlobalWork().context.getFilesDir() + "/tmptmptmp.data"), false);
                        try {
                            connect.writeTo(fileOutputStream3);
                            fileOutputStream3.close();
                            System.gc();
                            Thread.sleep(5L);
                            File file = new File(com.gdgohan.tapbattle.apk.Utility.GetGlobalWork().context.getFilesDir() + "/tmptmptmp.data");
                            if (file.exists()) {
                                bArr = new byte[(int) file.length()];
                                fileInputStream3 = new FileInputStream(file);
                                try {
                                    fileInputStream3.read(bArr, 0, (int) file.length());
                                } catch (Exception e) {
                                    fileInputStream2 = fileInputStream3;
                                    fileOutputStream2 = null;
                                    if (fileOutputStream2 != null) {
                                        try {
                                            fileOutputStream2.close();
                                        } catch (Exception e2) {
                                        }
                                    }
                                    if (fileInputStream2 != null) {
                                        try {
                                            fileInputStream2.close();
                                        } catch (Exception e3) {
                                        }
                                    }
                                    return null;
                                } catch (Throwable th) {
                                    th = th;
                                    fileInputStream = fileInputStream3;
                                    fileOutputStream = null;
                                    if (fileOutputStream != null) {
                                        try {
                                            fileOutputStream.close();
                                        } catch (Exception e4) {
                                        }
                                    }
                                    if (fileInputStream == null) {
                                        throw th;
                                    }
                                    try {
                                        fileInputStream.close();
                                        throw th;
                                    } catch (Exception e5) {
                                        throw th;
                                    }
                                }
                            } else {
                                fileInputStream3 = null;
                                bArr = null;
                            }
                            if (fileInputStream3 == null) {
                                return bArr;
                            }
                            try {
                                fileInputStream3.close();
                                return bArr;
                            } catch (Exception e6) {
                                return bArr;
                            }
                        } catch (Exception e7) {
                            fileInputStream2 = null;
                            fileOutputStream2 = fileOutputStream3;
                        } catch (Throwable th2) {
                            //th = th2;
                            fileInputStream = null;
                            fileOutputStream = fileOutputStream3;
                        }
                    } catch (Exception e8) {
                        fileInputStream2 = null;
                        fileOutputStream2 = null;
                    } catch (Throwable th3) {
                        //th = th3;
                        fileInputStream = null;
                        fileOutputStream = null;
                    }
                } catch (Exception e9) {
                    fileInputStream2 = null;
                    fileOutputStream2 = null;
                } catch (Throwable th4) {
                    //th = th4;
                    fileInputStream = null;
                    fileOutputStream = null;
                }
            }
            return null;
        } catch (Exception e10) {
            Log.e("HttpControl", "connectGet error:" + e10);
            return null;
        }
    }

    public static String connectPost(String str, String str2) {
        try {
            HttpPost httpPost = new HttpPost(str);
            httpPost.setEntity(new ByteArrayEntity(str2.getBytes()));
            httpPost.setHeader("Content-type", CONTENT_TYPE);
            HttpEntity connect = connect(httpPost);
            if (connect != null) {
                return EntityUtils.toString(connect, RES_STR_CODE);
            }
            return null;
        } catch (Exception e) {
            Log.e("HttpControl", "connectPost error:" + e);
            return null;
        }
    }

    public static String setUserAgent(String str, String str2, String str3, String str4, String str5) {
        if (str5 == null) {
            str5 = "";
        }
        _user_agent = "" + str + "/" + str2 + " (Revision " + str3 + "; " + str4 + "; ID " + str5 + ")";
        return _user_agent;
    }
}
